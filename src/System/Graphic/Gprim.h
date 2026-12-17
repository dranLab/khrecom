
#ifndef SYSTEM_GRAPHIC_GPRIM_H
#define SYSTEM_GRAPHIC_GPRIM_H

#include "khtypes.h"
#include "System/MainApp.h"
#include "System/HeapMan.h"
#include "System/Vector.h" /* CVector; FVECTOR and the basic graphics types (G_XY ... G_ST) through System/Coord.h */
#include "System/Graphic/TexInfo.h"
#include "System/Com.h" /* ALIGN: the packet sizes */

/* __FILE__ of this header in the original differs per includer ("System/Graphic/Gprim.h" in most, also
 * "c:/KHCOM/MainApp/System/Graphic/Gprim.h" and "System/../System/Graphic/Gprim.h"): define
 * GPRIM_H_PATH before including it to pick another one. Line numbers in messages are the original ones. */
#ifndef GPRIM_H_PATH
#define GPRIM_H_PATH "System/Graphic/Gprim.h"
#endif
#include "System/Graphic/Drawable.h" /* _ALPHA, ALPHA, G_LAYER, CDrawable: the original's Drawable.h */

typedef SHORT TDEG;
class CCoord;
class CCoords;
struct G_LINE {
    FVECTOR P0;
    FVECTOR P1;
    G_RGBA C0;
    G_RGBA C1;
    IVECTOR p0;
    IVECTOR p1;
};

struct G_STRIP {
    FVECTOR P;
    G_ST S;
    G_RGBA C;
    USHORT Term;
    USHORT Bone;
};

typedef CVector<G_LINE> G_LINE_VECTOR;
typedef CVector<G_STRIP> G_STRIP_VECTOR;

void ApplyMatrix(FVECTOR& v0, const FMATRIX& m0, const FVECTOR& v1);

/* The classes of System/Graphic/Gprim. Their vtables and out-of-line inline functions come out in Gprim.o, the
 * object with their first non-inline virtual functions. From here on the line numbers are the original's (its
 * .mdebug: CGPrim::initAttribute at 76, CCPrim::create's allocation at 613, CTPrim's at 684, C3DTPrim's
 * constructor at 1906); the blank runs keep them. The types above (G_LINE, G_STRIP, ...) sit elsewhere in the
 * original (no code of Gprim.h is below line 76), hence the #line. */
#line 72
class CGPrim : public CDrawable {
protected:
    UINT m_nAttribute;

    void initAttribute(UINT nABE, UINT nIIP, UINT nBackClip) {
        m_nAttribute = nABE | (nIIP << 1) | (nBackClip << 2);
    }
public:


    CGPrim() {
        m_iFlag = 0; /* the original's CDrawable() stores these two (Drawable.h:386); ours keeps CDrawable() empty: CModel's matched constructor stores them itself */
        m_nZ = 0;
        initAttribute(0, 1, 0);
        CDrawable::setSemiTrans(ALPHA_OFF);
        setTestFlag(0x5000D);





        m_LayerInfo._nID = 0;
        m_LayerInfo._nDepth = 0;
    }


    virtual ~CGPrim() {}



    void setSemiTrans(ALPHA nInAlpha) {
        CDrawable::setSemiTrans(nInAlpha);
        if (nInAlpha != ALPHA_OFF) m_nAttribute |= 1; else m_nAttribute &= ~1;
    }
    void setShading(UBYTE nIIP) { if (nIIP) m_nAttribute |= 2; else m_nAttribute &= ~2; }
    void setBackClip(UBYTE nBackClip) { if (nBackClip) m_nAttribute |= 4; else m_nAttribute &= ~4; }
    void setTexNearest(UBYTE nNearest) { if (nNearest) m_nAttribute |= 8; else m_nAttribute &= ~8; }

    INT isSemiTrans() { return (m_nAttribute & 1) ? TRUE : FALSE; } /* the original's form: its larger RTL gives CBBox::makePkt (Model) the gcse table size of the original */
    INT isShading() { return ((INT)m_nAttribute >> 1) & 1; }
    INT isBackClip() { return ((INT)m_nAttribute >> 2) & 1; }
    INT isTexNearest() { return ((INT)m_nAttribute >> 3) & 1; }


    virtual void disp();

    virtual FIX4 calcZ() { return 0; }
};














class CGTexPrim : public CGPrim {
protected:
    TexInfo* m_pTexInfo;
    static TexInfo* m_pTexCache;
    static INT m_nTmpTexArea;

public:
    CGTexPrim() :
        m_pTexInfo(NULL) {}

    void setTPage(const CHAR* pTexName);
    void setTPage(const TexInfo* pInInfo) { m_pTexInfo = (TexInfo*)pInInfo; }
    TexInfo* getTPage() const { return m_pTexInfo; }
    virtual UINT getPacketSize() const;
protected:
    ULONGLONG setTexture(const TexInfo* pInInfo, BOOL bOnly2D);



    ULONGLONG setTexture() { return setTexture(m_pTexInfo, FALSE); }
public:


    static void clearTexCache() { m_pTexCache = NULL; }

    static BOOL updateTexCache(const TexInfo* pInInfo) {
        if (pInInfo == m_pTexCache)
            return FALSE;
        m_pTexCache = (TexInfo*)pInInfo; return TRUE;
    }
    static void setTmpTexAreaForAllPrims(INT nArea) { m_nTmpTexArea = nArea; }
};












class CGTexPrim2D : public CGPrim {
protected:
    TexInfo* m_pTexInfo;
    static TexInfo* m_pTexCache[28];
    static USHORT m_nCacheIdx;
    static USHORT m_nCacheIdxOld;
public:
    CGTexPrim2D() :
        m_pTexInfo(NULL) {}

    void setTPage(const CHAR* pTexName);
    void setTPage(const TexInfo* pInInfo) { m_pTexInfo = (TexInfo*)pInInfo; }
    TexInfo* getTPage() const { return m_pTexInfo; }
    virtual UINT getPacketSize() const;
protected:
    ULONGLONG setTexture(const TexInfo* pInInfo, BOOL bOnly2D);



    ULONGLONG setTexture() { return setTexture(m_pTexInfo, FALSE); }
public:



    static void clearTexCache() {
        m_nCacheIdx = 0;
        for (INT i = 27; i >= 0; i--) m_pTexCache[i] = NULL;
    }

    static INT updateTexCache(const TexInfo* pInInfo) { INT size;
        for (INT i = 0; i < 28; i++) {
            if (pInInfo == m_pTexCache[i])
            {
                return i;
            }
        }
        size = pInInfo->_TexInfo._nTransSize >> 6;
        if (size == 0) size = 1;

        m_nCacheIdxOld = m_nCacheIdx;
        m_nCacheIdx += size;
        if (m_nCacheIdx > 28) {
            m_nCacheIdxOld = 0;
            m_nCacheIdx = size;
        }
        m_pTexCache[m_nCacheIdxOld] = (TexInfo*)pInInfo;
        for (INT i = m_nCacheIdxOld + 1; i < m_nCacheIdx; i++)
            m_pTexCache[i] = (TexInfo*)-1;
        return -1;
    }
};











class CScissoring : public CGPrim {
public:
    G_XY m_P0;
    G_XY m_P1;

    void setRect(G_XY& scissoringStart, G_XY& scissoringEnd);
    void setDefault();
    virtual UINT getPacketSize() const { return 3; }
private:
    virtual void makePkt();


};





































class CZFill : public CGPrim {
public:
    INT m_nZ;
    CZFill() { m_nZ = 0; }
    virtual UINT getPacketSize() const { return 32; }
private:
    virtual void makePkt();


};









class CTile : public CGPrim {
public:
    G_XYZ m_P0;
    G_XYZ m_P1;
    G_RGBA m_C0;
    virtual UINT getPacketSize() const { return 3; }

private:
    virtual FIX4 calcZ() { return m_P0.z; }
    virtual void makePkt();
};








class CSprt : public CGTexPrim {
public:
    G_XYZ m_P0;
    G_XYZ m_P1;
    G_RGBA m_C0;
    G_UV m_T0;
    G_UV m_T1;

    CSprt() {
        m_C0.set(0x80, 0x80, 0x80, 0x80);
    }


    void setUVWH(USHORT u, USHORT v, USHORT w, USHORT h) {
        FIX4 _x = w << 4; FIX4 _y = h << 4;
        m_P1.set(m_P0.x + _x, m_P0.y + _y);
        m_T0.set(u, v); m_T1.set(u + w, v + h);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 5; }
private:

    virtual FIX4 calcZ() { return m_P0.z; }
    virtual void makePkt();
};



class CPolyGT4 : public CGTexPrim {
public:
    G_XYZ m_P0;
    G_XYZ m_P1;
    G_XYZ m_P2;
    G_XYZ m_P3;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    G_RGBA m_C3;
    G_UV m_T0;
    G_UV m_T1;
    G_UV m_T2;
    G_UV m_T3;

    CPolyGT4() {
        m_C0.set(0x80, 0x80, 0x80, 0x80);





        m_C3 = m_C2 = m_C1 = m_C0;
    }






    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 8; }
private:

    virtual FIX4 calcZ() { return (m_P0.bufferZ() + m_P1.bufferZ() + m_P2.bufferZ() + m_P3.bufferZ()) >> 2; }
    virtual void makePkt();
};

class CPolyGT4ST : public CGTexPrim2D {
public:
    G_XY m_P0;
    G_XY m_P1;
    G_XY m_P2;
    G_XY m_P3;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    G_RGBA m_C3;
    G_ST m_T0;
    G_ST m_T1;
    G_ST m_T2;
    G_ST m_T3;

    virtual UINT getPacketSize() const { return CGTexPrim2D::getPacketSize() + 12; }

private:
    virtual void makePkt();

};









class CLineF2 : public CGPrim {
public:
    G_XYZ m_P0;
    G_XYZ m_P1;
    G_RGBA m_C0;
    virtual UINT getPacketSize() const { return 3; }

private:
    virtual FIX4 calcZ() { return (m_P0.bufferZ() + m_P1.bufferZ()) >> 1; }
    virtual void makePkt();
};




class CPolyG4 : public CGPrim {
public:
    G_XYZ m_P0;
    G_XYZ m_P1;
    G_XYZ m_P2;
    G_XYZ m_P3;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    G_RGBA m_C3;
    virtual UINT getPacketSize() const { return 6; }

private:
    virtual FIX4 calcZ() { return (m_P0.bufferZ() + m_P1.bufferZ() + m_P2.bufferZ() + m_P3.bufferZ()) >> 2; }
    virtual void makePkt();
};








class CCircle : public CGPrim {
public:
    G_XYZ m_P0;
    G_RGBA m_C0;
    G_RGBA m_C1;
    FIX4 m_RX;
    FIX4 m_RY;
    virtual UINT getPacketSize() const { return 104; }

protected:
    virtual FIX4 calcZ() { return m_P0.z; }
    virtual void makePkt();
};






class CScreenColoredMask : public CTile {
public:
    CScreenColoredMask();
};













































class C2DRot {
protected:
    FMATRIX m_Matrix;
    FLOAT m_fRot;
    G_XYZ m_Center;
public:
    void setCenter(/* parameters unknown */);
    G_XYZ& getCenter(/* parameters unknown */);
    void setRot(/* parameters unknown */);
    FLOAT getRot(/* parameters unknown */);

    void calcVert(IVECTOR& iv) {
        FVECTOR v;

        sceVu0ITOF4Vector(v.v, iv.v);
        ApplyMatrix(v, m_Matrix, v);
        sceVu0FTOI4Vector(iv.v, v.v);
    }
};





class CRotSprt : public CSprt, public C2DRot {
public:
private:
    virtual FIX4 calcZ() { return m_Center.z; }
    virtual void makePkt();




public:
    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 7; }
};

union FVERTEX {
    FVECTOR fP;
    IVECTOR iP;
    struct {
        int iPad[3];
        G_RGBA C;
    };
};

struct FTVERTEX {
    union {
        FVECTOR fT;
        IVECTOR iT;
    };
    union {
        FVECTOR fP;
        IVECTOR iP;
        struct {
            int iPad[3];
            G_RGBA C;
        };
    };
};





class CCPrim : public CGPrim {
private:
    UINT m_PRIM;
    UINT m_TEST;
    ULONGLONG m_CLAMP;
    ULONGLONG m_SCISSOR;
    UINT m_ALPHA;
public:
    INT m_iMax;
    FVERTEX* m_V;
    CCPrim() { init(); }
    virtual ~CCPrim() { remove(); }
#line 608 GPRIM_H_PATH

    void create(ULONGLONG iPrim, INT iVertexNum) {
        remove();
        m_PRIM = iPrim;
        m_iMax = iVertexNum;
        m_V = (FVERTEX*)com_malloc_d(iVertexNum * sizeof(FVERTEX), __FILE__ "(613)", (UINT)-1);
        KH_DEBUG(if (!m_V) AssertApp(__FILE__, __LINE__, "m_V", 0);)
    }

    void remove() {
        if (m_V) com_free(m_V); m_V = NULL;
        init();
    }
    void setTEST(ULONGLONG TEST) { m_TEST = TEST; }
    void setALPHA(ULONGLONG ALPHA) { m_ALPHA = (ALPHA >> 16) | ALPHA; }
    void setCLAMP(ULONGLONG CLAMP) { m_CLAMP = CLAMP; }
    void setSCISSOR(ULONGLONG SCISSOR) { m_SCISSOR = SCISSOR; }
    BOOL isRect(INT i, const FVECTOR* vRect);


    virtual UINT getPacketSize() const {



        UINT size = ALIGN(m_iMax * sizeof(FVERTEX), 16) + 0xD0;
        return size >> 4;
    }

private:

    void init() {
        m_V = NULL;
        m_iMax = 0;
        m_PRIM = 0;
        m_TEST = (UINT)-1;
        m_ALPHA = (UINT)-1;
        m_CLAMP = (ULONGLONG)-1;
        m_SCISSOR = (ULONGLONG)-1;
    }

    virtual FIX4 calcZ() {
        if (m_V && m_V->fP.z >= 0.0f) return (FIX4)m_V->fP.z << 4;
        return 0;
    }
    virtual void makePkt();
};












class CTPrim : public CGTexPrim {
private:
    UINT m_PRIM;
    UINT m_TEST;
    ULONGLONG m_CLAMP;
    ULONGLONG m_SCISSOR;
    UINT m_ALPHA;
public:
    INT m_iMax;
    FTVERTEX* m_V;
    CTPrim() { init(); }
    virtual ~CTPrim() { remove(); }
#line 679 GPRIM_H_PATH

    void create(ULONGLONG iPrim, INT iVertexNum) {
        remove();
        m_PRIM = iPrim;
        m_iMax = iVertexNum;
        m_V = (FTVERTEX*)com_malloc_d(iVertexNum * sizeof(FTVERTEX), __FILE__ "(684)", (UINT)-1);
        KH_DEBUG(if (!m_V) AssertApp(__FILE__, __LINE__, "m_V", 0);)
    }

    void remove() {
        if (m_V) com_free(m_V); m_V = NULL;
        init();
    }
    void setTEST(ULONGLONG TEST) { m_TEST = TEST; }
    void setALPHA(ULONGLONG ALPHA) { m_ALPHA = (ALPHA >> 16) | ALPHA; }
    void setCLAMP(ULONGLONG CLAMP) { m_CLAMP = CLAMP; }
    void setSCISSOR(ULONGLONG SCISSOR) { m_SCISSOR = SCISSOR; }
    BOOL isRect(INT i, const FVECTOR* vRect);


    virtual UINT getPacketSize() const {
        INT iNum;


        iNum = (ALIGN(m_iMax * 24 + 0x30, 16) + 0xA0) >> 4;
        iNum += CGTexPrim::getPacketSize();
        return iNum;
    }

private:

    void init() {
        m_V = NULL;
        m_iMax = 0;
        m_PRIM = 0;
        m_TEST = (UINT)-1;
        m_ALPHA = (UINT)-1;
        m_CLAMP = (ULONGLONG)-1;
        m_SCISSOR = (ULONGLONG)-1;
    }

    virtual FIX4 calcZ() {
        if (m_V && m_V->fP.z >= 0.0f) return (FIX4)m_V->fP.z << 4;
        return 0;
    }
    virtual void makePkt();
};
























/* The original's inline at 752-770 (.mdebug: inFVec, tmp, outVec128; all twelve insns at 768): a vertex clamped to the
 * screen, to fixed point; name ours. MATCH: lui/ori in the asm (as C operands the constants are hoisted: tested) */
inline u_long128 _screenClamp(const FVECTOR& inFVec) {
    u_long128 outVec128;
    u_long128 tmp;
    __asm__ volatile("lqc2 $vf4, 0x0(%2)\n"
                     "lui %0, 0x4500\n"
                     "lui %1, 0x457f\n"
                     "ori %1, %1, 0xf000\n"
                     "pextlw %0, %1, %0\n"
                     "pextlw %0, %0, %0\n"
                     "qmtc2.ni %0, $vf5\n"
                     "vadd.xy $vf4, $vf4, $vf5\n"
                     "vmaxz.xy $vf4, $vf4, $vf0z\n"
                     "vminiz.xy $vf4, $vf4, $vf5z\n"
                     "vftoi4.xyz $vf4, $vf4\n"
                     "qmfc2.ni %0, $vf4\n"
                     : "=r"(outVec128), "=&r"(tmp)
                     : "r"(&inFVec));
    return outVec128;
}

/* The original's colour inlines at 774-782 and 792-800 (.mdebug: the colour word loaded at 774, pextlb/pextlh at 780;
 * the qword loaded at 792, ppach/ppacb at 798; ref locals iCol/ivCol as here). Their names are ours. */
inline u_long128 _colToVec(UINT iCol) {
    u_long128 ivCol;




    __asm__ volatile("pextlb %0, $0, %1\n\tpextlh %0, $0, %0" : "=r"(ivCol) : "r"(iCol));
    return ivCol;
}









inline UINT _vecToCol(u_long128 iCol) {
    UINT ivCol;




    __asm__ volatile("ppach %0, $0, %1\n\tppacb %0, $0, %0" : "=r"(ivCol) : "r"(iCol));
    return ivCol;
}



/* The original's inline at 810-823 (.mdebug: the multiplier qword loaded at 810, all seven instructions at 821; in
 * 2DSprObj's move and FrecFont's makePkt): an unpacked colour times another, /128, clamped to 255. Name ours.
 * MATCH: one asm statement including the 0xFF load (C can't place it there: a TImode tmp adds por, a constant operand
 * is hoisted out of the vertex loop, a register local moves the product); the result ivCol tied to the colour keeps
 * v1/a0. The .mdebug has tmp (product) and ivCol (result) as body locals and the colour parameter unwritten (a parameter
 * fed by a nested inline is not listed: FrecFont, 2DSprObj); its name is ours. */
inline u_long128 _mulCol(u_long128 iCol, u_long128 iMul) {
    u_long128 ivCol;
    u_long128 tmp;

    __asm__ volatile("pmulth %1, %0, %2\n"
                     "addiu %0, $0, 0xff\n"
                     "pextlw %0, %0, %0\n"
                     "pcpyld %0, %0, %0\n"
                     "psrlw %1, %1, 7\n"
                     "pcgtw %0, %1, %0\n"
                     "por %0, %1, %0\n"
                     : "=r"(ivCol), "=r"(tmp) : "r"(iMul), "0"(iCol));
    return ivCol;
}

/* The original's inline at 827 (.mdebug: iCol, iMul; the colour word loaded at 827; only in FrecFont's makePkt): a
 * colour times another through the three inlines above. Name ours. */
inline UINT _mulColor(UINT iCol, UINT iMul) {
    return _vecToCol(_mulCol(_colToVec(iCol), _colToVec(iMul)));
}







































/* The original's inline at 871-881 (.mdebug: the u_long128 inIVec loaded at 871, pexcw/pexch/dsra32/pextlw into
 * ULONGLONG outVec64 at 879, $t0 as scratch): x, y, z of an IVECTOR to a GS XYZ word. Its name is ours. */
inline ULONGLONG _vecToXYZ(u_long128 inIVec) {
    ULONGLONG outVec64;
    __asm__ volatile("pexcw %0, %1\n"
                     "pexch $8, %1\n"
                     "dsra32 %0, %0, 4\n"
                     "pextlw %0, %0, $8\n"
                     : "=&r"(outVec64)
                     : "r"(inIVec)
                     : "$8");
    return outVec64;
}


































/* The original's inline at 920 (.mdebug: lui 1.0f and two pextlw, all at 920): the qword (1, 1, 1, 1); name ours.
 * MATCH: the lui in the asm (a constant operand is scheduled to the top of CModel's constructor) */
inline u_long128 _oneVector() {
    u_long128 out128;
    __asm__ volatile("lui %0, 0x3f80\n\tpextlw %0, %0, %0\n\tpextlw %0, %0, %0" : "=r"(out128));
    return out128;
}
































/* The original's inline at 957-966 (.mdebug: INT x, y, z, w set up at 957, locals tmp and out128, the three pextlw
 * at 964): the qword (x, y, z, w). Its name is ours. */
inline u_long128 _packWord(INT x, INT y, INT z, INT w) {
    u_long128 out128;
    u_long128 tmp;



    __asm__ volatile("pextlw %0, %3, %2\n\tpextlw %1, %5, %4\n\tpextlw %0, %1, %0"
                     : "=&r"(out128), "=r"(tmp) : "r"(x), "r"(z), "r"(y), "r"(w));
    return out128;
}
/* The original's inline at 969-975 (.mdebug: x, z set up at 969, out128, pcpyld at 973; 371 uses in 11 units): x low, z
 * high doubleword (GIF tags, A+D). Name ours. MATCH: asm volatile (plain: equal tags merge in Gprim's makePkt) */
inline u_long128 _makeQW(ULONGLONG x, ULONGLONG z) {
    u_long128 out128;


    __asm__ volatile("pcpyld %0, %2, %1" : "=r"(out128) : "r"(x), "r"(z));
    return out128;
}
/* The original's element inlines at 978-1055 (.mdebug: pcpyud 982, sll 992, dsra32 1001, sll 1011, dsra32/mtc1 1044,
 * por 1055; locals x, out64, out32, outf, tmp); names ours. MATCH: sll/dsra32 as asm (C casts add insns: tested) */
inline ULONGLONG _getHi64(u_long128 x) {
    ULONGLONG out64;


    __asm__ volatile("pcpyud %0, %1, $0" : "=r"(out64) : "r"(x));
    return out64;
}



inline INT _getX(u_long128 x) {
    INT out32;


    __asm__ volatile("sll %0, %1, 0" : "=r"(out32) : "r"(x));
    return out32;
}


inline INT _getY(u_long128 x) {
    INT out32;


    __asm__ volatile("dsra32 %0, %1, 0" : "=r"(out32) : "r"(x));
    return out32;
}


inline INT _getZ(u_long128 x) {
    INT out32;



    __asm__ volatile("sll %0, %1, 0" : "=r"(out32) : "r"(_getHi64(x)));
    return out32;
}

























inline FLOAT _hiToFloat(u_long128 x) {
    FLOAT outf;
    INT tmp;


    __asm__ volatile("dsra32 %1, %2, 0\n\tmtc1 %1, %0" : "=f"(outf), "=&r"(tmp) : "r"(x));
    return outf;
}






inline FLOAT _getW(u_long128 x) {
    /* the 64-bit high half goes in as u_long128: a por, as in the original */
    return _hiToFloat(_getHi64(x));
}












class C3DTile : public CGPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
public:
    FVECTOR m_Center;
    FVECTOR m_P0;
    FVECTOR m_P1;
    G_RGBA m_C0;
    CCoord* m_pCrd;

    C3DTile() {
        m_P0.set(-0.5f, -0.5f, 0.0f);
        m_P1.set(0.5f, 0.5f, 0.0f);
    }



    virtual UINT getPacketSize() const { return 3; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};








class C3DSprt : public CGTexPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
public:
    FVECTOR m_Center;
    FVECTOR m_P0;
    FVECTOR m_P1;
    G_RGBA m_C0;
    G_UV m_T0;
    G_UV m_T1;
    CCoord* m_pCrd;

    C3DSprt() {
        m_P0.set(-0.5f, -0.5f, 0.0f);
        m_P1.set(0.5f, 0.5f, 0.0f);
    }






    void setUVWH(USHORT u, USHORT v, USHORT w, USHORT h) {
        m_T0.set(u, v);
        m_T1.set(u + w, v + h);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 5; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};









class C3DRotSprt : public C3DSprt {
protected:
    IVECTOR p10;
    IVECTOR p01;
public:
    TDEG m_Rot;
    C3DRotSprt() { m_Rot = 0; }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 7; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};







class C3DPolyFT4 : public CGTexPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
    IVECTOR p3;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    FVECTOR m_P3;
    G_ST m_S0;
    G_ST m_S1;
    G_ST m_S2;
    G_ST m_S3;
    G_RGBA m_C0;
    CCoord* m_pCrd;
    C3DPolyFT4() {
        m_C0.col = 0x80808080;

        m_S0.set(0.0f, 0.0f);
        m_S1.set(1.0f, 0.0f);
        m_S2.set(0.0f, 1.0f);
        m_S3.set(1.0f, 1.0f);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 8; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};


class C3DPolyGT4 : public CGTexPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
    IVECTOR p3;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    FVECTOR m_P3;
    G_ST m_S0;
    G_ST m_S1;
    G_ST m_S2;
    G_ST m_S3;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    G_RGBA m_C3;
    CCoord* m_pCrd;
    C3DPolyGT4() {
        m_C0.col = 0x80808080;
        m_C1.col = 0x80808080;
        m_C2.col = 0x80808080;
        m_C3.col = 0x80808080;

        m_S0.set(0.0f, 0.0f);
        m_S1.set(1.0f, 0.0f);
        m_S2.set(0.0f, 1.0f);
        m_S3.set(1.0f, 1.0f);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 8; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};








class C3DPolyFT3 : public CGTexPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    G_ST m_S0;
    G_ST m_S1;
    G_ST m_S2;
    G_RGBA m_C0;
    CCoord* m_pCrd;
    C3DPolyFT3() {
        m_C0.col = 0x80808080;

        m_S0.set(0.0f, 0.0f);
        m_S1.set(1.0f, 0.0f);
        m_S2.set(0.0f, 1.0f);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 7; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};






class C3DPolyGT3 : public CGTexPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    G_ST m_S0;
    G_ST m_S1;
    G_ST m_S2;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    CCoord* m_pCrd;
    C3DPolyGT3() {
        m_C0.col = 0x80808080;
        m_C1.col = 0x80808080;
        m_C2.col = 0x80808080;

        m_S0.set(0.0f, 0.0f);
        m_S1.set(1.0f, 0.0f);
        m_S2.set(0.0f, 1.0f);
    }

    virtual UINT getPacketSize() const { return CGTexPrim::getPacketSize() + 7; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};





class C3DLine : public CGPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    G_RGBA m_C0;
    G_RGBA m_C1;
    CCoord* m_pCrd;
    /* MATCH: declared, unlike the other derived destructors (the original's is at line 1334, the class end: implicit);
     * implicit, ~CAvatar's inlined copies for lineX/Y/Z take other registers (its gcse fillers were tuned to this) */
    virtual ~C3DLine() {}
    virtual UINT getPacketSize() const { return 4; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};






class C3DLineCoord2 : public CGPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    G_RGBA m_C0;
    G_RGBA m_C1;
    CCoord* m_pCrd0;
    CCoord* m_pCrd1;
    virtual UINT getPacketSize() const { return 4; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};






class C3DLines : public CGPrim {
public:
    CCoord* m_pCrd;
    G_LINE_VECTOR m_vLINE;

    virtual UINT getPacketSize() const { return ALIGN(m_vLINE.size() * 40 + 16, 16) >> 4; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};


class C3DPolyG4 : public CGPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
    IVECTOR p3;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    FVECTOR m_P3;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    G_RGBA m_C3;
    CCoord* m_pCrd;
    virtual UINT getPacketSize() const { return 6; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};




class C3DPolyG3 : public CGPrim {
protected:
    IVECTOR p0;
    IVECTOR p1;
    IVECTOR p2;
public:
    FVECTOR m_P0;
    FVECTOR m_P1;
    FVECTOR m_P2;
    G_RGBA m_C0;
    G_RGBA m_C1;
    G_RGBA m_C2;
    CCoord* m_pCrd;
    virtual UINT getPacketSize() const { return 5; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();

};










class C3DCircle : public CGPrim {
    friend class C3DPointLight2;
protected:
    IVECTOR p0;
    IVECTOR p1;
public:
    FVECTOR m_Center;
    CCoord* m_pCrd;
    FLOAT m_R0;
    FLOAT m_Zoffset;
    G_RGBA m_C0;
    G_RGBA m_C1;
    C3DCircle() {}







    virtual UINT getPacketSize() const { return 104; }
protected:
    virtual FIX4 calcZ();
    virtual void makePkt();



};










class C3DPointLight : public C3DCircle {
public:
    FLOAT m_R00;
    INT m_Active;
    virtual UINT getPacketSize() const { return m_Active ? 308 : 204; }
private:
    virtual void makePkt();

};









class C3DPointLight2 : public CGPrim {
protected:
    IVECTOR p00[2];
    IVECTOR p01[2];
public:
    C3DCircle m_Cl[2];
    FLOAT m_R00;
    INT m_Active;
    INT m_nType;

    virtual UINT getPacketSize() const { return m_Active ? 412 : 204; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();
    BOOL _makePktSub(INT nIdx);

};


























class C3DStripBase : public CGPrim {
public:
    G_STRIP_VECTOR m_vVERT;
    FLOAT m_fGeta;
protected:
    FLOAT m_fGetaZ;
    CCoord* m_pCrd;
    CCoords* m_pObj;
    INT m_nType;

public:
    C3DStripBase() { m_pCrd = NULL; m_pObj = NULL; m_fGeta = 0.0f; }
    virtual UINT getPacketSize() const { return ALIGN(m_vVERT.size() * 32 + 16, 16) >> 4; }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();
    virtual QWdata* makePktSub(QWdata* pQw) = 0;
};









class C3DTexStripBase : public CGTexPrim {
public:
    G_STRIP_VECTOR m_vVERT;
    FLOAT m_fGeta;
protected:
    FLOAT m_fGetaZ;
    CCoord* m_pCrd;
    CCoords* m_pObj;
    INT m_nType;

public:
    C3DTexStripBase() { m_pCrd = NULL; m_pObj = NULL; m_fGeta = 0.0f; }
    virtual UINT getPacketSize() const { return (ALIGN(m_vVERT.size() * 48 + 48, 16) >> 4) + CGTexPrim::getPacketSize(); }
private:
    virtual FIX4 calcZ();
    virtual void makePkt();
    virtual QWdata* makePktSub(QWdata* pQw) = 0;



};


















class C3DLineStrip : public C3DStripBase {
public:
    C3DLineStrip() { m_nType = 2; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DLineStripCoord : public C3DStripBase {
public:
    C3DLineStripCoord() { m_nType = 2; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DLineTStrip : public C3DTexStripBase {
public:
    C3DLineTStrip() { m_nType = 2; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DLineTStripCoord : public C3DTexStripBase {
public:
    C3DLineTStripCoord() { m_nType = 2; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyStrip : public C3DStripBase {
public:
    C3DPolyStrip() { m_nType = 4; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyStripCoord : public C3DStripBase {
public:
    C3DPolyStripCoord() { m_nType = 4; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyTStrip : public C3DTexStripBase {
public:
    C3DPolyTStrip() { m_nType = 4; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyTStripCoord : public C3DTexStripBase {
public:
    C3DPolyTStripCoord() { m_nType = 4; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyFan : public C3DStripBase {
public:
    C3DPolyFan() { m_nType = 5; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyFanCoord : public C3DStripBase {
public:
    C3DPolyFanCoord() { m_nType = 5; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyTFan : public C3DTexStripBase {
public:
    C3DPolyTFan() { m_nType = 5; }
    void setCoord(CCoord* p) { m_pCrd = p; }
    CCoord* getCoord() { return m_pCrd; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};






class C3DPolyTFanCoord : public C3DTexStripBase {
public:
    C3DPolyTFanCoord() { m_nType = 5; }
    void setObject(CCoords* p) { m_pObj = p; }
    CCoords* getObject() { return m_pObj; }

private:
    virtual QWdata* makePktSub(QWdata* pQw);
};



















class C3DCPrim : public CGPrim {
private:
    static unsigned char m_PackReglist[8];
    UINT m_PRIM;
    UINT m_TEST;
    ULONGLONG m_CLAMP;
    ULONGLONG m_SCISSOR;
    UINT m_ALPHA;
    UINT m_ZBUF;
    CCoord* m_pCrd;
    CCoords* m_pObj;
    FLOAT m_fGetaZ;
    INT m_iZ;
public:
    FLOAT m_fGeta;
    USHORT m_iRep;
    USHORT m_iMax;
    G_STRIP* m_V;

    C3DCPrim() { _init(); }
    virtual ~C3DCPrim() { remove(); }


    void create(ULONGLONG iPrim, INT iVertexNum, CCoord* pCParent, INT iRep) { _create(iPrim, iVertexNum, pCParent, NULL, iRep); }
    void create(ULONGLONG iPrim, INT iVertexNum, CCoords* pOParent, INT iRep) { _create(iPrim, iVertexNum, NULL, pOParent, iRep); }
    void create(ULONGLONG iPrim, INT iVertexNum) { _create(iPrim, iVertexNum, NULL, NULL, 0); }


    void remove() {
        if (m_V) com_free(m_V); m_V = NULL;
        _init();
    }

    void setTEST(ULONGLONG TEST) { m_TEST = TEST; }

    void setALPHA(ULONGLONG ALPHA) { m_ALPHA = (ALPHA >> 16) | ALPHA; }

    void setCLAMP(ULONGLONG CLAMP) { m_CLAMP = CLAMP; }

    void setSCISSOR(ULONGLONG SCISSOR) { m_SCISSOR = SCISSOR; }

    void setZBUF(ULONGLONG ZBUF) { m_ZBUF = ((ZBUF >> 2) & 0xF0000000) | ZBUF; }

    CCoord* getCoordPtr() const { return m_pCrd; }
    CCoords* getObjPtr() const { return m_pObj; }

    void setCalcZ(INT iZ) { m_iZ = iZ; }


    virtual UINT getPacketSize() const {
        INT iNum;
        if (m_PackReglist[m_PRIM & 7]) {


            iNum = (ALIGN(m_iMax * 16 + 0x30, 16) + 0xA0) >> 4;

        } else {


            iNum = (ALIGN(m_iMax * 32 + 16, 16) + 0xA0) >> 4;
        }
        return iNum;
    }
private:
    void _init();
    void _create(ULONGLONG iPrim, INT iVertexNum, CCoord* pCParent, CCoords* pOParent, INT iRep);
    virtual FIX4 calcZ();
    virtual void makePkt();
    QWdata* makePkt_None(QWdata* pQw);
    QWdata* makePkt_Line0(QWdata* pQw);
    QWdata* makePkt_LineStrip0(QWdata* pQw);
    QWdata* makePkt_Triangle0(QWdata* pQw);
    QWdata* makePkt_TriangleStrip0(QWdata* pQw);
    QWdata* makePkt_TriangleFan0(QWdata* pQw);
    QWdata* makePkt_Line1(QWdata* pQw);
    QWdata* makePkt_LineStrip1(QWdata* pQw);
    QWdata* makePkt_Triangle1(QWdata* pQw);
    QWdata* makePkt_TriangleStrip1(QWdata* pQw);
    QWdata* makePkt_TriangleFan1(QWdata* pQw);
};

















class C3DTPrim : public CGTexPrim {
private:
    static unsigned char m_PackReglist[8];
    UINT m_PRIM;
    UINT m_TEST;
    ULONGLONG m_CLAMP;
    ULONGLONG m_SCISSOR;
    UINT m_ALPHA;
    UINT m_ZBUF;
    CCoord* m_pCrd;
    CCoords* m_pObj;
    FLOAT m_fGetaZ;
    INT m_iZ;
public:
    FLOAT m_fGeta;
    USHORT m_iRep;
    USHORT m_iMax;
    G_STRIP* m_V;

    C3DTPrim() { _init(); }
    virtual ~C3DTPrim() { remove(); }


    void create(ULONGLONG iPrim, INT iVertexNum, CCoord* pCParent, INT iRep) { _create(iPrim, iVertexNum, pCParent, NULL, iRep); }
    void create(ULONGLONG iPrim, INT iVertexNum, CCoords* pOParent, INT iRep) { _create(iPrim, iVertexNum, NULL, pOParent, iRep); }
    void create(ULONGLONG iPrim, INT iVertexNum) { _create(iPrim, iVertexNum, NULL, NULL, 0); }


    void remove() {
        if (m_V) com_free(m_V); m_V = NULL;
        _init();
    }

    void setTEST(ULONGLONG TEST) { m_TEST = TEST; }

    void setALPHA(ULONGLONG ALPHA) { m_ALPHA = (ALPHA >> 16) | ALPHA; }

    void setCLAMP(ULONGLONG CLAMP) { m_CLAMP = CLAMP; }

    void setSCISSOR(ULONGLONG SCISSOR) { m_SCISSOR = SCISSOR; }

    void setZBUF(ULONGLONG ZBUF) { m_ZBUF = ((ZBUF >> 2) & 0xF0000000) | ZBUF; }

    CCoord* getCoordPtr() const { return m_pCrd; }
    CCoords* getObjPtr() const { return m_pObj; }

    void setCalcZ(INT iZ) { m_iZ = iZ; }


    virtual UINT getPacketSize() const {
        INT iNum;
        if (m_PackReglist[m_PRIM & 7]) {


            iNum = (ALIGN(m_iMax * 24 + 0x30, 16) + 0xA0) >> 4;

        } else {


            iNum = (ALIGN(m_iMax * 48 + 0x30, 16) + 0xA0) >> 4;
        }
        iNum += CGTexPrim::getPacketSize();
        return iNum;
    }
private:
    void _init();
    void _create(ULONGLONG iPrim, INT iVertexNum, CCoord* pCParent, CCoords* pOParent, INT iRep);
    virtual FIX4 calcZ();
    virtual void makePkt();
    QWdata* makePkt_None(QWdata* pQw);
    QWdata* makePkt_Line0(QWdata* pQw);
    QWdata* makePkt_LineStrip0(QWdata* pQw);
    QWdata* makePkt_Triangle0(QWdata* pQw);
    QWdata* makePkt_TriangleStrip0(QWdata* pQw);
    QWdata* makePkt_TriangleFan0(QWdata* pQw);
    QWdata* makePkt_Line1(QWdata* pQw);
    QWdata* makePkt_LineStrip1(QWdata* pQw);
    QWdata* makePkt_Triangle1(QWdata* pQw);
    QWdata* makePkt_TriangleStrip1(QWdata* pQw);
    QWdata* makePkt_TriangleFan1(QWdata* pQw);
};

#endif /* SYSTEM_GRAPHIC_GPRIM_H */
