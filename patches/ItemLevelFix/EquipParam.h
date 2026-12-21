#pragma once
#include "typedefs.h"

typedef struct EquipParam EquipParam, *PEquipParam;

typedef struct ccCharParamElement ccCharParamElement, *PccCharParamElement;

typedef struct ccBattleEffect ccBattleEffect, *PccBattleEffect;

typedef enum ArmorType : short {
    NONE=0,
    LIGHT=1,
    MEDIUM=2,
    HEAVY=3
} ArmorType;

typedef struct ccBattleAbility ccBattleAbility, *PccBattleAbility;

typedef struct ccAttribute ccAttribute, *PccAttribute;

typedef struct ccTolerance ccTolerance, *PccTolerance;

struct ccTolerance { /* PlaceHolder Structure */
    short soul;
    short body;
};

struct ccBattleEffect { /* PlaceHolder Structure */
    short life_drain;
    short skill_drain;
    short critical_hit;
    short death;
    short no_damage;
};

struct ccAttribute { /* PlaceHolder Structure */
    short earth;
    short water;
    short fire;
    short wood;
    short light;
    short dark;
};

struct ccBattleAbility { /* PlaceHolder Structure */
    short attack;
    short defense;
    short accuracy;
    short evasion;
    short magic_attack;
    short magic_defense;
    short magic_accuracy;
    short magic_evasion;
};

struct ccCharParamElement { /* PlaceHolder Structure */
    struct ccBattleAbility battleAbility;
    struct ccAttribute attribute;
    struct ccTolerance tolerance;
};

struct EquipParam {
    char *name;
    char *model;
    undefined field2_0x8;
    undefined field3_0x9;
    struct ccCharParamElement charParamElement;
    struct ccBattleEffect battleEffect;
    char editCode[4];
    enum ArmorType armor_type;
    undefined field8_0x3a;
    undefined field9_0x3b;
    undefined field10_0x3c;
    undefined field11_0x3d;
    undefined field12_0x3e;
    undefined field13_0x3f;
    undefined field14_0x40;
    undefined field15_0x41;
    undefined field16_0x42;
    undefined field17_0x43;
    undefined field18_0x44;
    undefined field19_0x45;
    undefined field20_0x46;
    undefined field21_0x47;
    int price;
    char *description;
};

