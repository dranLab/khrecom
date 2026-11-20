#ifndef GAME_COLLISION_COLLMAPCAMERA_H
#define GAME_COLLISION_COLLMAPCAMERA_H

#include "khtypes.h"
#include "System/Vector.h"
#include "Game/Collision/CollMap.h"

class CCMCSemiModelList;
class CCollisionList;





class CCollMapCamera : public CCollMap {
public:
    static CCMCSemiModelList* m_pSemiModelList;

private:
    static BOOL m_fgForceStop;

private:
    BOOL m_fgListExist; /* 0x2c */

public:
    CCollMapCamera();
    virtual ~CCollMapCamera();
    static void setFgForceStop(BOOL fg)
    {
        m_fgForceStop = fg;
        if (fg) clearList();
    }
    virtual INT collideMap();
    INT collideMapTrueCamera(INT fgContinue);
    BOOL checkBGforCamera(FVECTOR& vPos, FVECTOR& vAim, FVECTOR& vOutPos, BOOL fgTransparency);

private:
    INT collideRide(CCollisionList* pList, INT fgTrue);
    static void clearList();
};

/* the original's .mdebug: CMCSemiModel and CCMCSemiModelList follow CCollMapCamera in all 135 includers;
   CCMCSemiModelList's destructor sits on lines 60-61 here */
class CMCSemiModel : public CSJointT<CMCSemiModel> {
public:
    FVECTOR center;     /* 0x10 */
    FLOAT transparency; /* 0x20 */
    INT flag;           /* 0x24 */
};






class CCMCSemiModelList : public CSJointListT<CMCSemiModel> {
public:
    virtual ~CCMCSemiModelList()
    {
        for (CMCSemiModel *__p = getHead(), *__pn = __p ? __p->getNext() : NULL; __p; __p = __pn, __pn = __pn ? __pn->getNext() : NULL) delete __p;
        resetParam();
    }
};

#endif /* GAME_COLLISION_COLLMAPCAMERA_H */
