using Ps2IsoTools.UDF;
using System.CommandLine;
using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Text.RegularExpressions;

record FragmentPatch(string name, int address, byte[] bytes);
struct ELFSection {
    public uint name_offset;

    public int address;

    public uint offset;
    public uint size;

    public string name;
};

struct ELFSymbol {
    public uint   name_offset;
    public int    address;
    public uint   size;
    public byte   info;
    public byte   other;
    public ushort shndx;

    public string name;
}


struct PatchData {
    public string Name { get; set; }
    public string Description { get; set; }

    public List<PatchInstruction> Instructions { get; set; }
}
struct PatchInstruction {
    public string Name { get; set; }
    public string Type { get; set; }
    public string TargetFile { get; set; }

    // ELF/Call
    public string Elf { get; set; }
    public string Symbol { get; set; }

    // Bytes
    public int TargetAddress { get; set; }
    public List<byte> Bytes { get; set; }

}

[JsonSourceGenerationOptions(WriteIndented = true)]
[JsonSerializable(typeof(PatchData))]
[JsonSerializable(typeof(PatchInstruction))]
[JsonSerializable(typeof(PatchInstruction[]))]
partial class SourceGenerationContext : JsonSerializerContext { }
partial class FragmentPatcher {

    static readonly Dictionary<string, int> FileToOffset = new() {
        {"DATA\\gcmnf.prg", 0x537600},
        {"HACK_00.ELF"    , 0xFFF00},
        {"HACK_01.ELF"    , 0xFFF00}
    };

    [GeneratedRegex("0x[0-9a-fA-F]+")]
    private static partial Regex NaiveHexRegex();

    private static readonly JsonSerializerOptions sourceGenOptions = new() {
        TypeInfoResolver = SourceGenerationContext.Default
    };

    static void Main(string[] args) {
        Argument<FileInfo> inputArgument = new("input") {
            Description = "The iso file to patch",
        };
        inputArgument.AcceptExistingOnly();

        Argument<FileInfo> outputArgument = new("output") {
            Description = "Path to create the patched iso",
        };
        outputArgument.AcceptLegalFilePathsOnly();

        Argument<List<string>> patchesArgument = new("patch") {
            Description = "Patches to apply",
        };


        Dictionary<string, (PatchData data, string path)> patches = new(StringComparer.InvariantCultureIgnoreCase);
        foreach (string patchFolder in Directory.EnumerateDirectories("patches")) {
            string patchDataPath = Path.Combine(patchFolder, @"patch.json");
            if (File.Exists(patchDataPath)) {
                string jsonString = File.ReadAllText(patchDataPath);

                jsonString = NaiveHexRegex().Replace(jsonString, match => {
                    string result = Convert.ToInt32(match.Value, 16).ToString();
                    return result;
                });

                PatchData? patchData = JsonSerializer.Deserialize<PatchData>(jsonString, sourceGenOptions);
                if (patchData.HasValue) {
                    patches[patchData.Value.Name] = (patchData.Value, patchFolder);
                }
            }
        }
        patchesArgument.AcceptOnlyFromAmong(StringComparer.InvariantCultureIgnoreCase, [.. patches.Keys]);

        Command patchCommand = new("patch", "Apply patches") { inputArgument, outputArgument, patchesArgument };
        patchCommand.SetAction(parseResult => {
            List<string>? requested_patches = parseResult.GetValue(patchesArgument);
            if (requested_patches.Count == 0) {
                Console.WriteLine("Apply which patches?");
                ListPatches(patches);
                requested_patches.AddRange(Console.ReadLine()?.Split(" "));

                if (requested_patches.Count == 0) {
                    Console.WriteLine($"No patches selected");
                    return 0;
                }
                var unknown_patches = requested_patches.Where(k => !patches.Keys.Contains(k)).ToArray();
                if (unknown_patches.Length > 0) {
                    Console.WriteLine($"Unknown patches:\n    {string.Join("\n    ", unknown_patches)}");
                    return 1;
                }
            }
            return PatchAction(
                parseResult.GetValue(inputArgument),
                parseResult.GetValue(outputArgument),
                requested_patches.Select(x => patches[x]).ToList());
            });

        Command listCommand = new("list", "List available patches");
        listCommand.SetAction(parseResult => ListPatches(patches));

        RootCommand rootCommand = new();
        rootCommand.Subcommands.Add(patchCommand);
        rootCommand.Subcommands.Add(listCommand);

        rootCommand.Parse(args).Invoke();
    }

    static void ListPatches(Dictionary<string, (PatchData data, string path)> patches) {
        int longest = patches.Max(kv => kv.Key.Length);
        var strings = patches.Select((kv) => $"    {kv.Key.PadRight(longest)} : {kv.Value.data.Description}");

        Console.WriteLine($"Available patches:\n{string.Join("\n", strings)}");
    }

    static int PatchAction(FileInfo input, FileInfo output, List<(PatchData data, string path)> patches) {
        if (!input.Exists) {
            Console.WriteLine($"Couldn't find {input}");
            return 1;
        }

        if (output.Exists) {
            output.Delete();
        }
        try {
            input.CopyTo(output.FullName);
        } catch (Exception e) {
            Console.WriteLine(e.Message);
            return 1;
        }

        if (!output.Exists) {
            Console.WriteLine($"Couldn't create {output}");
            return 1;
        }

        return ApplyPatches(output, patches) ? 0 : 1;
    }

    static private readonly Dictionary<string, Dictionary<string, ELFSymbol>> PatchSymbols = [];
    static (byte[] bytes, int address, Dictionary<string, ELFSymbol> symbols) ReadElf(string path) {
        byte[] patch_data;
        Dictionary<string, ELFSection> sections;
        Dictionary<string, ELFSymbol> symbols = [];
        using (var fs = File.OpenRead(path)) {
            using (var patch_file = new BinaryReader(fs)) {
                patch_file.BaseStream.Seek(0x20, SeekOrigin.Begin);
                uint e_shoff = patch_file.ReadUInt32();

                patch_file.BaseStream.Seek(0x2E, SeekOrigin.Begin);
                int e_shentsize = patch_file.ReadInt16();
                int e_shnum = patch_file.ReadInt16();
                int e_shstrndx = patch_file.ReadInt16();

                List<ELFSection> section_list = [];
                for (int i = 0; i < e_shnum; i++) {
                    ELFSection section = new();
                    long section_start = e_shoff + i * e_shentsize;


                    patch_file.BaseStream.Seek(section_start, SeekOrigin.Begin);
                    section.name_offset = patch_file.ReadUInt32();


                    patch_file.BaseStream.Seek(section_start + 12, SeekOrigin.Begin);
                    section.address = patch_file.ReadInt32();
                    section.offset  = patch_file.ReadUInt32();
                    section.size    = patch_file.ReadUInt32();

                    section_list.Add(section);
                }
                patch_file.BaseStream.Seek(section_list[e_shstrndx].offset, SeekOrigin.Begin);
                byte[] name_bytes = new byte[section_list[e_shstrndx].size];
                patch_file.Read(name_bytes, 0, (int)section_list[e_shstrndx].size);

                sections = section_list.Select(section => {
                    int start, end;
                    start = end = (int)section.name_offset;
                    while (name_bytes[end] != 0) end++;
                    section.name = Encoding.UTF8.GetString(name_bytes, start, end - start);
                    return section;
                }).ToDictionary(section => section.name);


                {
                    ELFSection text = sections[".text"];
                    uint start = text.offset;
                    uint end = start + text.size;

                    if (sections.TryGetValue(".rodata", out ELFSection rodata)) {
                        end = rodata.offset + rodata.size;
                    } else if (sections.TryGetValue(".data", out ELFSection data)) {
                        end = data.offset + data.size;
                    }

                    patch_data = new byte[end - start];
                    patch_file.BaseStream.Seek(start, SeekOrigin.Begin);
                    patch_file.Read(patch_data);
                }


                ELFSection symtab = sections[".symtab"];
                ELFSection strtab = sections[".strtab"];

                name_bytes = new byte[strtab.size];
                patch_file.BaseStream.Seek(strtab.offset, SeekOrigin.Begin);
                patch_file.Read(name_bytes, 0, (int)strtab.size);
                patch_file.BaseStream.Seek(symtab.offset, SeekOrigin.Begin);

                for (int i = 0; i < symtab.size / 16; i++) {
                    ELFSymbol symbol = new() {
                        name_offset = patch_file.ReadUInt32(),
                        address = patch_file.ReadInt32(),
                        size = patch_file.ReadUInt32(),
                        info = patch_file.ReadByte(),
                        other = patch_file.ReadByte(),
                        shndx = patch_file.ReadUInt16()
                    };

                    if (symbol.name_offset > 0) {
                        int start, end;
                        start = end = (int)symbol.name_offset;
                        while (name_bytes[end] != 0) end++;
                        symbol.name = Encoding.UTF8.GetString(name_bytes, start, end - start);
                    } else {
                        continue;
                    }
                    symbols[symbol.name] = symbol;
                }

            }
        }
        Console.WriteLine($"{path} patch size: {patch_data.Length}");

        return (patch_data, sections[".text"].address, symbols);
    }

    static bool BuildPatch(PatchData patchData, string patchPath, Dictionary<string, List<FragmentPatch>> fileToPatches) {
        FragmentPatch patch = new("", 0, []);
        foreach (PatchInstruction patchInfo in patchData.Instructions) {
            Console.WriteLine($"Parsing {patchInfo.Name}");
            switch (patchInfo.Type) {
                case "elf":
                    string elfPath = Path.Combine(patchPath, patchInfo.Elf);
                    if (!File.Exists(elfPath)) {
                        Console.WriteLine($"Couldn't find {elfPath}");
                        return false;
                    }
                    var elfPatch = ReadElf(elfPath);
                    PatchSymbols[patchInfo.Elf] = elfPatch.symbols;

                    patch = new(patchInfo.Name, elfPatch.address - FileToOffset[patchInfo.TargetFile],
                                                     elfPatch.bytes);
                    break;

                case "bytes":
                    patch = new(patchInfo.Name, patchInfo.TargetAddress - FileToOffset[patchInfo.TargetFile], patchInfo.Bytes.ToArray());
                    break;

                case "call":
                    if (PatchSymbols.TryGetValue(patchInfo.Elf, out var symbols)) {
                        if (symbols.TryGetValue(patchInfo.Symbol, out var symbol)) {
                            int call_instruction = 0x0C000000 | (symbol.address / 4);
                            patch = new(patchInfo.Name, patchInfo.TargetAddress - FileToOffset[patchInfo.TargetFile],
                                        [
                                            (byte)((call_instruction >>  0) & 0xFF),
                                                    (byte)((call_instruction >>  8) & 0xFF),
                                                    (byte)((call_instruction >> 16) & 0xFF),
                                                    (byte)((call_instruction >> 24) & 0xFF),
                                                ]);
                        }
                    } else {
                        Console.WriteLine($"Couldn't find symbol {patchInfo.Symbol} in {patchInfo.Elf}");
                        return false;
                    }
                    break;

                default:
                    Console.WriteLine($"Unknown patch type {patchInfo.Type}");
                    return false;
            }
            if (fileToPatches.TryGetValue(patchInfo.TargetFile, out List<FragmentPatch>? patches)) {
                patches.Add(patch);
            } else {
                fileToPatches[patchInfo.TargetFile] = [patch];
            }
        }
        return true;
    }

    static bool ApplyPatches(FileInfo iso, List<(PatchData data, string path)> patchDatas) {
        Dictionary<string, List<FragmentPatch>> fileToPatches = [];

        foreach ((PatchData data, string path) in patchDatas) {
            if (!BuildPatch(data, path, fileToPatches)) return false;
        }

        using (var editor = new UdfEditor(iso.FullName)) {
            foreach ((string file, List<FragmentPatch> patches) in fileToPatches) {
                var fileId = editor.GetFileByName(file);
                if (fileId is not null) {
                    using (BinaryWriter bw = new(editor.GetFileStream(fileId))) {

                        foreach (FragmentPatch patch in patches) {
                            bw.Seek(patch.address, SeekOrigin.Begin);
                            bw.Write(patch.bytes);
                            Console.WriteLine($"Applied {patch.name} to {file} at {patch.address}");
                        }
                    }
                } else {
                    Console.WriteLine($"Failed to find {file} in target iso");
                }
            }

        }
        return true;
    }
}
