#include "ccSystem.h"
#include "ccMenuCtrl.h"
#include "SkillParam.h"
#include "ccChar.h"
#include "PlayerData.h"
#include "ItemParam.h"

typedef struct ccFont ccFont, *PccFont;
struct ccFont {
    ccSprite sprite;
};

extern ccSystem*   ccSys;
extern ccChar*     cmndTarget;
extern ccChar*     cmndTargetPrev;
extern ccFont*     font;
extern PlayerData* playerData;

extern byte        ccCheckTarget (ccChar * param_1);
extern void        DispButton(ccMenuWindow *menuWindow,int param_1);
extern void        ccFont_SetType(ccFont *font,int param_1);
extern void        ccFont_MakeNum(ccFont *font,int param_1,int param_2,ulong param_3);
extern void        ccSprite_MakePacketStr(ccSprite *sprite,char *param_1,int param_2);
extern SkillParam* ccGetSkillParam(int param_1);
extern ItemParam*  ccGetItemParam(int param_1);
extern void        strcpy(char* _dest, char* _src);
extern void        strcat(char* _dest, char* _src);
extern void        ccMenuWindow_SetType(ccMenuWindow* menuWindow, int param_1);
extern void        ccSprite_SetPos(ccSprite *this,int param_1,int param_2);
extern void        ccSprite_SetAlpha(ccSprite *this, uint param_1);
extern void        ccSprite_SetColorFromPreset(ccSprite *this,int param_1);
extern void        ccSprite_SetColor(ccSprite *this,ulong param_1);


//ulong DAT_002fb4e0 = 0x0000000080488080;
//ulong DAT_002fb4e0 = 0x8002333000B00081;
//ulong DAT_002fb4e0 = 0x80808048; // BGR
