#pragma once
#include "typedefs.h"
#include "EquipParam.h"

void entry(int level, EquipParam *param_2) __attribute__ ((section (".text.entry")));
static void modify_stat(short* stat, int adjustment) __attribute__ ((always_inline));
