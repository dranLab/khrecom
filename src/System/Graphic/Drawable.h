#ifndef SYSTEM_GRAPHIC_DRAWABLE_H
#define SYSTEM_GRAPHIC_DRAWABLE_H

/* The original's System/Graphic/Drawable.h (no ref file: the ref puts CDrawable into DispList.h, ALPHA into Model.h,
 * G_LAYER into ModelMan.h). Its .mdebug file records name it in 38 objects (as "c:/KHCOM/MainApp/..." in DispList),
 * with ALPHA's inlines on lines 24-57 and CDrawable's on 386-448; the #lines put ours on those lines where the
 * markers tell which inline sits where. It has no strings (no __FILE__/__LINE__ site). */
#include "khtypes.h"

enum _ALPHA {
    ALPHA_OFF = 0,
    ALPHA_BLEND = 1,
    ALPHA_PLUS = 2,
    ALPHA_MINUS = 3,
    ALPHA_MUL = 4,
    _ALPHA_MODE_MASK = 15,
    _USE_DST_FLAG = 128,
    ALPHA_DST_BLEND = 129,
    ALPHA_DST_PLUS = 130,
    ALPHA_DST_MINUS = 131,
    _USE_VALUE_FLAG = 64,
    ALPHA_VALUE_BLEND = 65,
    ALPHA_VALUE_PLUS = 66,
    ALPHA_VALUE_MINUS = 67
};

/* Passed by value, ALPHA keeps the value in a register in CGPrim's constructor (array of C3DPolyG4), and the
 * user-defined operator= keeps the CGPrim vtable store in C3DLines' constructor (both in the ref). */
union ALPHA {
    USHORT _value;
    struct {
        BYTE alphaMode;
        BYTE alphaValue;
    };
#line 24
    ALPHA& operator=(const ALPHA& a) {
        _value = a._value;
        return *this;
    }
#line 35
    ALPHA() {}
    ALPHA(_ALPHA nMode) { _value = nMode; }
    ALPHA(INT nMode) { _value = nMode; }

    BOOL operator==(_ALPHA nMode) const { return _value == nMode; }

    BOOL operator!=(_ALPHA nMode) const { return _value != nMode; }

    operator int() const { return _value; }

    BYTE getAlphaMode() const { return alphaMode; }
    void setAlphaMode(/* parameters unknown */);
    BYTE getAlphaValue() const { return alphaValue; }
    void setAlphaValue(/* parameters unknown */);
};
union G_LAYER {
    INT _nInfo;
    struct {
        USHORT _nID;
        USHORT _nDepth;
    };
};

/* The original's CDrawable::getPacketSize/makePkt are pure (their vtable slots hold __pure_virtual). */
class CDrawable {
    friend class CDispListBase; // MATCH: System/Graphic/DispList links primitives (friends are not in the debug info)
    friend class CDispList;
    friend class CDispListSemi;
    friend class CDispListSemiBase;
    friend class CDispListSemiSingleSort;
    friend class CDispListWithoutZ;
    friend class CDispListShadowDraw;
    friend class CDispListShadowMap;
    friend struct OTtag;
    friend class CModelMan;     // MATCH: System/Graphic/ModelMan reads the layer and calls makePkt
private:
    CDrawable* m_pNext;
protected:
    FIX4 m_nZ;
    USHORT m_iFlag;
    ALPHA m_nAlphaMode;
    UINT m_nTestFlag;
    G_LAYER m_LayerInfo;
public:
#line 386
    CDrawable() { m_iFlag = 0; m_nZ = 0; }
    virtual void disp();
    virtual UINT getPacketSize() const = 0;
private:
    virtual void makePkt() = 0;
#line 398
    CDrawable* getNextDrawable() { return m_pNext; }


    void setNextDrawable(/* parameters unknown */);
public:
#line 413
    void setLayer(USHORT nID, USHORT nDepth) { m_LayerInfo._nID = nID; m_LayerInfo._nDepth = nDepth; }
    void setLayerDepth(USHORT nInDepth) { m_LayerInfo._nDepth = nInDepth; }
    void setLayerFG(USHORT nDepth) { setLayer(3, nDepth); }
    void setLayerBG(USHORT nDepth) { setLayer(2, nDepth); }
    void setLayerDirect(/* parameters unknown */);

    USHORT getLayerID() const { return m_LayerInfo._nID; }
    USHORT getLayerDepth() const { return m_LayerInfo._nDepth; }
    G_LAYER getLayerInfo(/* parameters unknown */);

    void setAlphaTestEnable(/* parameters unknown */);
    void setAlphaTestDefault(/* parameters unknown */);
    void setDstAlphaTestEnable(/* parameters unknown */);
    void setDstAlphaMode(/* parameters unknown */);
    void setDepthTestEnable(/* parameters unknown */);
    void setDepthTestCmp(/* parameters unknown */);



    void setTestFlag(UINT nFlag) { m_nTestFlag = nFlag; }
    ULONGLONG getTestFlag() const { return m_nTestFlag; }


    void setSemiTrans(ALPHA nInAlpha) { m_nAlphaMode = nInAlpha; }
    ALPHA getSemiTrans() const { return m_nAlphaMode; }


    void setZ(FIX4 nZ) { m_nZ = nZ; }
    FIX4 getZ() const { return m_nZ; }

    void setFlag(/* parameters unknown */);
    void resetFlag(/* parameters unknown */);
    USHORT getFlag(/* parameters unknown */);
    void setSemiSort(/* parameters unknown */);
    BOOL isSemiSort(/* parameters unknown */);
    void copyAttribute(/* parameters unknown */);
};

#endif
