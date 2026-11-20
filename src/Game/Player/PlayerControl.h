#ifndef GAME_PLAYER_PLAYERCONTROL_H
#define GAME_PLAYER_PLAYERCONTROL_H

#include "khtypes.h"
#include "System/PadHandler.h"
#include "System/Com.h"
enum Houkou {
    HOUKOU_NUTRAL = 0,
    HOUKOU_UP = 1,
    HOUKOU_LEFT = 2,
    HOUKOU_RIGHT = 3,
    HOUKOU_DOWN = 4
};

class CPlayerPad : public CPadHandler {
    friend class CPlayer; // MATCH: Game/Player/Player (initStartWait, setConfuse) writes m_uiPadFlag (friends are not in the debug info)
private:
    UINT m_uiPadFlag;
    FLOAT m_fDir;
    FLOAT m_fPower;
    FLOAT m_fPreDir;
    FLOAT m_fPrePower;
    Houkou m_Houkou;
    Houkou m_PreHoukou;
    FLOAT m_fDirR;
    FLOAT m_fPowerR;
    FLOAT m_fPreDirR;
    FLOAT m_fPrePowerR;
    Houkou m_HoukouR;
    Houkou m_PreHoukouR;
    FLOAT m_fViewDir;
    UINT m_padLA;
    UINT m_padRA;
    UINT m_padLB;
    UINT m_padRB;

public:
    CPlayerPad();
    ~CPlayerPad();
    void getPadInfo();
    void clearPadInfo();
    /* the inlines on the original's PlayerControl.h lines (62-64, 78, 87, 113-114, from the line markers) */
#line 62
    FLOAT getAnalogDir() { return m_fDir; }
    FLOAT getAnalogPower() { return m_fPower; }
    Houkou getAnalogHoukou() { return m_Houkou; }
    FLOAT getAnalogDirR() { return m_fDirR; }
    FLOAT getAnalogPowerR() { return m_fPowerR; }
    Houkou getAnalogHoukouR() { return m_HoukouR; }
    BOOL isTrgJump();
    BOOL isTrgDefense();
    BOOL isTrgAttack();
    BOOL isTrgLockon();
    BOOL isRTrgLockon();
    BOOL isDownLockon();
    BOOL isTrgStock();
    BOOL isTrgStockSkill();
#line 78
    BOOL isTrgSkill() { return isTrgStock(); } /* body from the callers: a 78 marker on their isTrgStock call (no out-of-line copy in PlayerControl) */
    BOOL isRTrgJump();
    BOOL isDownJump();
    BOOL isRTrgAvoid();
#line 87
    FLOAT getAnalogViewDir() { return m_fViewDir; }
    Houkou getHoukouFromAngle(FLOAT inAngle);
    FLOAT convViewDir(FLOAT pad_dir);
    BOOL isTrgRollDeckR();
    BOOL isTrgRollDeckL();
    BOOL isTrgChangeDeck();
    BOOL isTrgReloadDeck();
    BOOL isDownReloadDeck();
    BOOL isDownRollDeckR();
    BOOL isDownRollDeckL();
    BOOL isDownGlide();
    BOOL isTrgShortCutReload();
    BOOL isTrgShortCutCard();
    BOOL isTrgCancelStock();
    BOOL isChangeHoukouR();
    BOOL dbgIsTrgCommonInput(UINT b, UINT pad);
    BOOL dbgIsDownCommonInput(UINT b, UINT pad);
    BOOL isTrgBattleChange();
    BOOL isTrgWarpStartPos();
    BOOL isDownDebugMode();
#line 113
    void enableControl(UINT inFlag, UINT bit) { MODIFY_FLAG(m_uiPadFlag, inFlag, bit); } /* sets inFlag, clears bit: chkAtelControl (0, 1) and (1, 0), enablePadControl (inFlag, inFlag ^ 1), enableDbgPadControl (inFlag << 1, ^ 2: the xor carries the caller's line); names from enablePadControl's .mdebug (the ref prints inline-only methods without parameters, as ALPHA::setZ()) */
    BOOL isControl() { return TEST_FLAG(m_uiPadFlag, 1); }
    BOOL isTrgAnyPad();
};

#endif // GAME_PLAYER_PLAYERCONTROL_H
