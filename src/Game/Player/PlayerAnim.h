#ifndef GAME_PLAYER_PLAYERANIM_H
#define GAME_PLAYER_PLAYERANIM_H

#include "khtypes.h"

#define ANIM_MAX 71

struct MOT_NAME_TBL {
    CHAR* pFileName;
    INT iIndex;
};

namespace PL_ANIM {
extern MOT_NAME_TBL g_MotNameTbl_sora[72];
extern MOT_NAME_TBL* g_MotNameTbl[7];
extern char* g_pPlayerModelName[7];
}

#endif // GAME_PLAYER_PLAYERANIM_H
