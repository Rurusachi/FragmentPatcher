#include "fragment.h"

inline static void modify_stat(short* stat, int adjustment) {
    short base_value = *stat;

    if (base_value < 0) {
        adjustment *= -1;
    }
    *stat = ((base_value * 100 - base_value * adjustment) / 100);
}

void entry(int level, EquipParam *param_2) {
    int equip_level = 0;
    for (int i = 4; param_2->description[i] >= 0x30 && param_2->description[i] <= 0x39; i = i + 1) {
        equip_level = (equip_level + (param_2->description[i] - 0x30)) * 10;
    }
    int level_difference = equip_level / 10 - level;

    if (0 < level_difference) {
        int stat_adjustment = level_difference * 2;
        if (95 < stat_adjustment) {
            stat_adjustment = 95;
        }

        modify_stat(&param_2->charParamElement.battleAbility.attack, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.defense, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.accuracy, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.evasion, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.magic_attack, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.magic_defense, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.magic_accuracy, stat_adjustment);
        modify_stat(&param_2->charParamElement.battleAbility.magic_evasion, stat_adjustment);
        
        modify_stat(&param_2->charParamElement.attribute.earth, stat_adjustment);
        modify_stat(&param_2->charParamElement.attribute.water, stat_adjustment);
        modify_stat(&param_2->charParamElement.attribute.fire, stat_adjustment);
        modify_stat(&param_2->charParamElement.attribute.wood, stat_adjustment);
        modify_stat(&param_2->charParamElement.attribute.light, stat_adjustment);
        modify_stat(&param_2->charParamElement.attribute.dark, stat_adjustment);
        
        modify_stat(&param_2->charParamElement.tolerance.soul, stat_adjustment);
        modify_stat(&param_2->charParamElement.tolerance.body, stat_adjustment);
    }
    return;
}