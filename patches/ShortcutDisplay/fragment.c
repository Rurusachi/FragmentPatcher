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


    if (shortcut_offset != -1 && menuCtrl->current_menu == -1) {
        // Show shortcuts
        ulong tempFontColor0 = font->sprite.color0;
        ulong tempFontColor1 = font->sprite.color1;
        ulong tempWindowColor0 = menuCtrl->window0->sprite.color0;
        ulong tempWindowColor1 = menuCtrl->window0->sprite.color1;
        
        ccFont_SetType(font, 1);
        ccSprite_SetColorFromPreset(&font->sprite, 7);
        ccSprite_SetAlpha(&font->sprite, 0x80);

        ccMenuWindow_SetType(menuCtrl->window0, 1);
        ccSprite_SetColorFromPreset(&menuCtrl->window0->sprite, 7);
        ccSprite_SetAlpha(&menuCtrl->window0->sprite, 0x80);

        for (int i = 0; i < 4; i++) {
            int curr_shortcut = shortcut_offset + i;
            menuCtrl->window0->sprite.pos_x = pos_x;
            menuCtrl->window0->sprite.pos_y = pos_y * (i+1);
            DispButton(menuCtrl->window0, i);

            font->sprite.pos_x = pos_x + 10;
            font->sprite.pos_y = pos_y * (i+1) - 5;

            if (playerData->shortcuts.types[curr_shortcut] == SKILL) {
                SkillParam* skillParam = ccGetSkillParam(playerData->shortcuts.ids[curr_shortcut]);
                ccSprite_MakePacketStr(&font->sprite, skillParam->name, 0);
            } else if (playerData->shortcuts.types[curr_shortcut] == ITEM) {
                ItemParam* itemParam = ccGetItemParam((playerData->shortcuts.categories[curr_shortcut] << 16) | playerData->shortcuts.ids[curr_shortcut]);
                ccSprite_MakePacketStr(&font->sprite, itemParam->name, 0);
            } else if (playerData->shortcuts.types[curr_shortcut] == MESSAGE) {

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
