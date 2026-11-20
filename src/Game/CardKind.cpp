#include "Game/CardKind.h"
#include "System/Ctd/CtdMan.h"
#include "Game/SceneInfo.h"

#line 231

LPCTSTR CARD::getName() {
    static LPCTSTR pBlankText = "";

    if (m_nKind < 0xDB) {
        return cardDataTbl[m_nKind].pName;
    } else if (m_nKind == 0xDB) {
        return CCtdMan::getText(CSceneInfo::getCurrentRoomID() + 0xFE);
    } else {
        if (CSceneInfo::getRoomInfo(-1) == NULL) {
            return "";
        }
        return CCtdMan::getText(CSceneInfo::getCurrentFloorNumber() * 2 + 0x122 + (CSceneInfo::getCurrentRoomID() != 0));
    }
}

// SOURCE DATA: .data .rodata
// SOURCE DATA SLUS_217.99_retail: .data .rodata
