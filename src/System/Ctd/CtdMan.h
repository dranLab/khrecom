#ifndef SYSTEM_CTD_CTDMAN_H
#define SYSTEM_CTD_CTDMAN_H

#include "khtypes.h"
#include "System/MainApp.h"
#include "System/HeapMan.h"
#include "System/SJoint.h"

/* __FILE__ of this header in the original differs per includer ("System/CTD/CtdMan.h" in most, also
 * "System/Ctd/CtdMan.h" and "c:/KHCOM/MainApp/System/CTD/CtdMan.h"): define CTDMAN_H_PATH before
 * including it to pick another one. Line numbers below are the original ones (__LINE__ in messages). */
#ifndef CTDMAN_H_PATH
#define CTDMAN_H_PATH "System/CTD/CtdMan.h"
#endif

struct CtdHeader {
    char sig[4];
    USHORT nBlock;
    USHORT nText;
    UINT textAddrArea;
    UINT textDataArea;
};

struct CtdBlock {
    UINT id;
    UINT wndColor;
    UINT txtColor;
    UINT txtExColor;
    CHAR** ppText;
    USHORT nText;
    USHORT posX;
    USHORT posY;
    USHORT sizeX;
    USHORT sizeY;
    USHORT wndStyle;
    USHORT fntStyle;
    USHORT fntSize;
    USHORT fntSpaceX;
    USHORT fntSpaceY;
    USHORT txtMarginX;
    USHORT txtMarginY;
    USHORT cyobiType;
    SHORT cyobiPos;
};
class CCtdList;
class CCtdMan;


#line 20 CTDMAN_H_PATH
class CCtdMan {
public:
    static CCtdMan* m_pInstance;
private:
    static CCtdList* m_pCtdList;
public:
    CCtdMan();
    virtual ~CCtdMan();
    void setup();
    void dispose();

#line 37
    static CCtdMan& initialize() {
        KH_DEBUG(if (m_pInstance != NULL) AssertApp(__FILE__, __LINE__, "__null == m_pInstance", 0);)
        m_pInstance = new KH_AT("(39)") CCtdMan;
        KH_DEBUG(if (!m_pInstance) AssertApp(__FILE__, __LINE__, "m_pInstance", 0);)
        m_pInstance->setup();
        return *m_pInstance;
    }

    static void finalize() {
        delete m_pInstance; m_pInstance = NULL;
    }

    static CCtdMan& instance() {
        CCtdMan*& pInstance = m_pInstance; /* MATCH: read through a reference (RsrcData _setupCTD, LevelUp main: the load stays after preceding stores); its insns are on line 50 in the original */
#line 50
        KH_DEBUG(if (!pInstance) AssertApp(__FILE__, __LINE__, "m_pInstance", 0);)
        return *pInstance;
    }
    void initializeData(void* pDtHead);
    void disposeData(void* pDtHead);


    static CHAR* getText(UINT ctdID) { return instance()._getText(ctdID); }
    static CHAR* getStr(UINT ctdID) { return instance()._getText(ctdID); }
    static CtdBlock* getCtdBlock(UINT ctdID, CHAR** pOutText) { return instance()._getCtdBlock(ctdID, pOutText); }
    static INT sprintf(LPSTR inBuf, UINT inBufSize, UINT inSrcCtdID, UINT (&ctdID)[4]) {
        return instance()._sprintf(inBuf, inBufSize, inSrcCtdID, ctdID); }
    static INT sprintf(LPSTR inBuf, UINT inBufSize, const CHAR* inSrcStr, UINT (&ctdID)[4]) {
        return instance()._sprintf(inBuf, inBufSize, inSrcStr, ctdID); }
    static INT sprintf(LPSTR inBuf, UINT inBufSize, const CHAR* inSrcStr, const CHAR* (&pWord)[4], CHAR** outbuf) {
        return instance()._sprintf(inBuf, inBufSize, inSrcStr, pWord, outbuf); }

private:
    CHAR* _getText(UINT ctdID);
    CtdBlock* _getCtdBlock(UINT ctdID, CHAR** pOutText);
    INT _sprintf(LPSTR inBuf, UINT inBufSize, UINT inSrcCtdID, UINT (&ctdID)[4]);
    INT _sprintf(LPSTR inBuf, UINT inBufSize, const CHAR* inSrcStr, UINT (&ctdID)[4]);
    INT _sprintf(LPSTR inBuf, UINT inBufSize, const CHAR* inSrcStr, const CHAR* (&pWord)[4], CHAR** outBuf);
};

/* CCtd and CCtdList: the original's line markers put their destructors on CtdMan.h:116 and 130-131 */
#line 109
class CCtd : public CSJointT<CCtd> {
public:
    INT m_id;
    INT m_nBlock;
    INT m_nText;
    CHAR** m_ppText;
    CtdBlock* m_pCtdBlock;
};

#line 128
class CCtdList : public CSJointListT<CCtd> {
public:
    ~CCtdList() {
        for (CCtd *__p = getHead(), *__pn = __p ? __p->getNext() : NULL; __p != NULL; __p = __pn, __pn = __pn ? __pn->getNext() : NULL) { delete __p; } resetParam();
    }
};

#endif /* SYSTEM_CTD_CTDMAN_H */
