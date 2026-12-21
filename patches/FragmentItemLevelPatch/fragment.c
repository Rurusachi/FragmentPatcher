#include "fragment.h"

inline static void modify_stat(short* stat, int adjustment) {
    short base_value = *stat;
    
    //int sign;
    //if (base_value < 0) {
    //    sign = -1;
    //}
    //else {
    //    sign = 1;
    //}
    //*stat = ((base_value * 100 - sign * base_value * adjustment) / 100);

    //*stat = (short)(base_value * (1 - (sign * adjustment / 100)));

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

    //short base_stat;
    //int sign;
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



        //base_stat = (param_2->charParamElement).battleAbility.attack;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        ////(param_2->charParamElement).battleAbility.attack = (short)apply_adjustment(base_stat, stat_adjustment, sign);
        //modify_stat(&(param_2->charParamElement).battleAbility.attack, stat_adjustment);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.defense;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.defense = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.accuracy;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.accuracy = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.evasion;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.evasion = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.magic_attack;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.magic_attack = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.magic_defense;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.magic_defense = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.magic_accuracy;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.magic_accuracy = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).battleAbility.magic_evasion;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).battleAbility.magic_evasion = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.earth;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.earth = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.water;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.water = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.fire;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.fire = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.wood;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.wood = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.light;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.light = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).attribute.dark;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).attribute.dark = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).tolerance.soul;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).tolerance.soul = (short)apply_adjustment(base_stat, stat_adjustment, sign);
//
//
        //base_stat = (param_2->charParamElement).tolerance.body;
        //if (base_stat < 0) {
        //    sign = -1;
        //}
        //else {
        //    sign = 1;
        //}
        //(param_2->charParamElement).tolerance.body = (short)apply_adjustment(base_stat, stat_adjustment, sign);
    }
    return;
}