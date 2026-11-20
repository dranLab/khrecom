#ifndef GAME_COLLPARAM_H
#define GAME_COLLPARAM_H

#include "khtypes.h"
#include "Game/AttackKind.h"

struct BONE_OFFSET { // 0x20
    /* 0x00 */ char szBoneName[16];
    /* 0x10 */ INT iBoneIndex;
    /* 0x14 */ FLOAT fOffsetX;
    /* 0x18 */ FLOAT fOffsetY;
    /* 0x1c */ FLOAT fOffsetZ;
};

struct BODY_COLL_PARAM { // 0x50
    /* 0x00 */ BONE_OFFSET BoneOffset[2];
    /* 0x40 */ INT iCollType;
    /* 0x44 */ FLOAT fRadius;
    /* 0x48 */ UINT uiFlag;
    /* 0x4c */ FLOAT fCoefficient;
};

struct ATK_COLL_PARAM { // 0xa0
    /* 0x00 */ BONE_OFFSET BoneOffset[2];
    /* 0x40 */ char szName[16];
    /* 0x50 */ INT iMotIndex;
    /* 0x54 */ INT iCollType;
    /* 0x58 */ FLOAT fRadius;
    /* 0x5c */ TIMEQ tqStartTime;
    /* 0x60 */ TIMEQ tqEndTime;
    /* 0x64 */ INT iAtkDataIndex;
    /* 0x68 */ INT iAtkKind;
    /* 0x6c */ INT iHitEffectNo;
    /* 0x70 */ char szHitEffectDpx[32];
    /* 0x90 */ INT iHitSEFileID;
    /* 0x94 */ INT iHitSESEID;
    /* 0x98 */ BOOL bEnable;
    /* 0x9c */ UINT uiFlag;

    void setFlag(/* parameters unknown */);
    ATK_KIND getAtkKind() const;
    UINT isNoLoop() const { return uiFlag & 1; }
    UINT isFinish() const { return uiFlag & 2; }
};

struct OTHER_PARAM { // 0xc0
    /* 0x00 */ BONE_OFFSET LockOnPos;
    /* 0x20 */ BONE_OFFSET BadStatusPos;
    /* 0x40 */ BONE_OFFSET AppearPos;
    /* 0x60 */ BONE_OFFSET DeathPos;
    /* 0x80 */ char szAppearEffectDpx[16];
    /* 0x90 */ char szDeathEffectDpx[16];
    /* 0xa0 */ INT iAppearEffectNo;
    /* 0xa4 */ INT iDeathEffectNo1;
    /* 0xa8 */ INT iDeathEffectNo2;
    /* 0xac */ FLOAT fBadStatusScale;
    /* 0xb0 */ INT iDisappearEffectNo;
    /* 0xb4 */ int pad[3];
};

struct COLL_PARAM_HEADER {
    /* 0x00 */ char szCode[4];
    /* 0x04 */ UINT uiVersion;
    /* 0x08 */ INT iBodyCollParamNum;
    /* 0x0c */ BODY_COLL_PARAM* pBodyCollParam;
    /* 0x10 */ INT iAtkCollParamNum;
    /* 0x14 */ ATK_COLL_PARAM* pAtkCollParam;
    /* 0x18 */ OTHER_PARAM* pOtherParam;

    BOOL addrMapping();
};

#endif // GAME_COLLPARAM_H
