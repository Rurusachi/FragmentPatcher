# FragmentPatcher

This is a command-line tool for applying patches to .Hack Fragment. Use `FragmentPatcher --help` to see all commands.


Commands:
- `FragmentPatcher patch <input> <output> <patchName>` to apply patches to an iso (multiple patches can be applied at once)
- `FragmentPatcher list` to show a list of patches


Patches:
- ShortcutDisplay : Displays registered shortcuts in the top-left corner of the screen when holding down a shoulder button.
- ItemLevelFix    : Fixes a bug with the english patch where equipping items above your level does not apply a penalty.


Note: ShortcutDisplay requires the english translation patch to have already been applied to the iso. \
(Has only been tested with an iso patched with https://github.com/Finzenku/FragmentUpdater)


Usage examples:
- `FragmentPatcher patch "path/to/dotHack fragment (EN).iso" "path/to/dotHack fragment (EN) patched.iso" ShortcutDisplay`
- `FragmentPatcher patch "path/to/dotHack fragment (EN).iso" "path/to/dotHack fragment (EN) patched.iso" ShortcutDisplay ItemLevelFix`
