#include "fragment.h"

const float pos_x = 20.0; // 20.0
const float pos_y = 20.0; // 20.0 + 20 * i
const float break_gauge_pos_x = 150.0; // 59
const float break_gauge_pos_y = 120.0; // 142

int displayButton(ccMenuCtrl* menuCtrl) {
    int shortcut_offset;
    int shoulder_buttons = ccSys->pad0.buttons0 & (L1 | R1 | L2 | R2);
    if        (shoulder_buttons == L1) {
        shortcut_offset = 0;
    } else if (shoulder_buttons == R1) {
        shortcut_offset = 4;
    } else if (shoulder_buttons == L2) {
        shortcut_offset = 8;
    } else if (shoulder_buttons == R2) {
        shortcut_offset = 12;
    } else {
        shortcut_offset = -1;
    }

    if (shortcut_offset != -1) {
        // Show shortcuts
        ulong tempFontColor0 = font->sprite.color0;
        ulong tempFontColor1 = font->sprite.color1;
        ulong tempWindowColor0 = menuCtrl->window0->sprite.color0;
        ulong tempWindowColor1 = menuCtrl->window0->sprite.color1;

        ccSprite_SetColorFromPreset(&font->sprite, 7);
        // ccSprite_SetColor(&font->sprite, 0x0000000080802080);
        ccSprite_SetAlpha(&font->sprite, 0x80);
        // font->sprite.color0 = (DAT_002fb4e0 & 0xff) | ((DAT_002fb4e0 & 0xff00) << 0x18);
        // //font->sprite.color1 = (font->sprite.color1 & 0xffffffff00000000) | (DAT_002fb4e0 & 0xff0000) >> 0x10;
        // //font->sprite.color1 = font->sprite.color1 | (ulong)menuCtrl->field58_0x3c << 0x20;
        // font->sprite.color1 = ((DAT_002fb4e0 & 0xff0000) >> 0x10) | (((ulong)menuCtrl->field58_0x3c) << 0x20);

        ccMenuWindow_SetType(menuCtrl->window0, 1);
        ccSprite_SetColorFromPreset(&menuCtrl->window0->sprite, 7);
        ccSprite_SetAlpha(&menuCtrl->window0->sprite, 0x80);
        // menuCtrl->window0->sprite.color0 = (ColorPreset7 & 0xff) | ((ColorPreset7 & 0xff00) << 0x18);
        // //menuCtrl->window0->sprite.color1 = (menuCtrl->window0->sprite.color1 & 0xffffffff00000000) | (ColorPreset7 & 0xff0000) >> 0x10;
        // //menuCtrl->window0->sprite.color1 = menuCtrl->window0->sprite.color1 | (ulong)menuCtrl->field54_0x38 << 0x20;
        // menuCtrl->window0->sprite.color1 = ((ColorPreset7 & 0xff0000) >> 0x10) | (((ulong)menuCtrl->field54_0x38) << 0x20);


        for (int i = 0; i < 4; i++) {
            int curr_shortcut = shortcut_offset + i;
            menuCtrl->window0->sprite.pos_x = pos_x;
            menuCtrl->window0->sprite.pos_y = pos_y * (i+1);
            DispButton(menuCtrl->window0, i);

            ccFont_SetType(font, 1);
            font->sprite.pos_x = pos_x + 10;
            font->sprite.pos_y = pos_y * (i+1) - 5;

            if (playerData->shortcuts.types[curr_shortcut] == SKILL) {
                SkillParam* skillParam = ccGetSkillParam(playerData->shortcuts.ids[curr_shortcut]);
                ccSprite_MakePacketStr(&font->sprite, skillParam->name, 0);
            } else if (playerData->shortcuts.types[curr_shortcut] == ITEM) {
                ItemParam* itemParam = ccGetItemParam((playerData->shortcuts.categories[curr_shortcut] << 16) | playerData->shortcuts.ids[curr_shortcut]);
                ccSprite_MakePacketStr(&font->sprite, itemParam->name, 0);
            } else if (playerData->shortcuts.types[curr_shortcut] == MESSAGE) {
                // char prepared_string[100];
                // strcpy(prepared_string, "Message: ");
                // strcat(prepared_string, playerData->shortcuts.messages[curr_shortcut]);
                // ccSprite_MakePacketStr(&font->sprite, prepared_string, 0);

                ccSprite_MakePacketStr(&font->sprite, playerData->shortcuts.messages[curr_shortcut], 0);
            } else {
                ccSprite_MakePacketStr(&font->sprite, "-", 0);
            }

        }
        font->sprite.color0 = tempFontColor0;
        font->sprite.color1 = tempFontColor1;
        menuCtrl->window0->sprite.color0 = tempWindowColor0;
        menuCtrl->window0->sprite.color1 = tempWindowColor1;
    }

    byte bVar12 = ccCheckTarget(cmndTarget);
    return bVar12;
}
