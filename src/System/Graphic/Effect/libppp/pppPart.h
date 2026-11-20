#ifndef SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPPART_H
#define SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPPART_H

#include "khtypes.h"
#include "sdk/libvu0.h"
#include "sdk/libgraph.h"
#include "System/Graphic/Effect/libppp/pppfunctbl.h"
#include "System/Graphic/Effect/libppp/pppAlloc.h"

/* Core particle (ppp) types shared by the libppp units (C). The ref's pppPart.h has pppSVECTOR, pppVsfSt,
   pppPDataVal, pppMngSt and pppEnvSt; the other ppp types are in the ref's types.h only (no header), here in
   its order. */

typedef int word;

typedef struct { /* 0xc */
    float x;
    float y;
    float z;
} pppFVECTOR;

typedef struct { /* 0xc */
    word x;
    word y;
    word z;
} pppIVECTOR;

typedef struct {
    short x;
    short y;
    short z;
} pppSVECTOR;

typedef union { /* 0x4 */
    struct {
        u_char r;
        u_char g;
        u_char b;
        u_char a;
    };
} pppCVECTOR;

typedef union { /* 0x8 */
    struct {
        short r;
        short g;
        short b;
        short a;
    };
} pppHCVECTOR;

typedef struct { /* 0x24 */
    word nvert;
    word nnorm;
    word npoly;
    word tex0l;
    word tex0h;
    pppSVECTOR *vert;
    pppSVECTOR *norm;
    struct _OMD_H *omd;
    word nPacketSize;
} pppModelSt;

typedef struct { /* 0x8 */
    long *shape;
    word nPacketSize;
} pppShapeSt;

typedef struct { /* 0x8 */
    short modelno;
    short indexn;
    u_short *index;
} pppVsfSt;

typedef struct { /* 0x4 */
    word time;
} pppCDT;

typedef struct _pppCtrlData { /* 0x4 */
    word time;
    char dt[0];
} pppCtrlData;

typedef struct _pppCtrlTable { /* 0x10 */
    pppProg *prog;
    u_short dtbytes;
    u_short ctrldtn;
    pppCtrlData *ctrldt;
    word *useVal;
} pppCtrlTable;

typedef struct _pppPData { /* 0x28 */
    struct _pppPData *next;
    long *cvoff;
    struct {
        word dummy : 1;
    } flag;
    struct {
        word notdrawf : 1;
        word drawf : 1;
    } status;
    word startFrameInit;
    word totalFrame;
    word loopFrame0;
    word loopFrame1;
    word valbytes;
    short prio;
    short ctrlTablen;
    pppCtrlTable ctrlTable[0];
} pppPData;

typedef struct _pppPDataVal { /* 0x10 */
    pppPData *pdt;
    struct _pppPObject *pobj;
    word startFrame;
    u_short pobjn;
    u_char pdtno;
    u_char cdummy[1];
} pppPDataVal;

typedef struct _pppPObject { /* 0xa0 */
    struct _pppPObject *next;
    struct _pppPObject *ppobj;
    pppPDataVal *pdtval;
    word time;
    sceVu0FMATRIX cmat;
    sceVu0FMATRIX dmat;
    pppSVECTOR *lpvert;
    pppSVECTOR *lpnorm;
    pppCtrlData **lpcdt;
    u_char appearf;
    u_char loop_in;
    u_char loop_start0;
    u_char dummy[1];
    char val[0];
} pppPObject;

typedef struct _pppPEtcData { /* 0x110 */
    float afBbox[32];
    sceVu0FVECTOR vecOffset;
    sceVu0IVECTOR ivecAngle;
    sceVu0FVECTOR vecScale;
    u_char abUseTexture[16];
    u_char abUseShape[16];
    u_char abUseRsd[16];
    u_char abUseVsf[16];
    int nWorkMemSize;
    int nPacketMemSize;
    u_char bViewClipStop;
    u_char bChrScale;
    u_char bBindPosOnly;
    u_char bNonAmbient;
    u_short ushSeNo;
    u_short ushSeVolAdd;
    float fSeWait;
    int nBoneNo;
    float fWait;
    int nRes[1];
} pppPEtcData;

typedef struct _pppMngSt { /* 0xd0 */
    union {
        sceVu0FMATRIX parMat;
        struct {
            sceVu0FVECTOR parRot[3];
            sceVu0FVECTOR parLoc;
        };
    };
    sceVu0FVECTOR parScl;
    sceVu0FVECTOR parCol;
    sceVu0FVECTOR parChrScl;
    word startFrame;
    word totalFrame;
    word time;
    word otime;
    word skip_frame;
    word progn;
    word pdtn;
    word newtime;
    pppPData *m_pdata;
    pppPObject *m_pobj;
    pppProg **m_prog;
    pppPData **m_lppdt;
    pppPDataVal *m_pdtval;
    u_char partLoopf;
    u_char partLoopEndf;
    u_short usef;
    char *pchDpd;
    pppPEtcData *pEtc;
    u_char bViewClip;
    u_char bTexVramBlock;
    u_char bClutVramBlock;
    u_char bDpdId;
    float fFrameTimeAccum;
    short shTexpStart;
    short shClutpStart;
    float fWaitCt;
    u_char bDrawPriority;
    u_char bFlagStop;
    u_char bBoolFollowCam;
    u_char bBoolNoViewClip;
    u_char bBoolSlow;
    u_char bEnd;
    u_char Pad[2];
} pppMngSt;

typedef struct { /* 0x1c */
    pppMemMng heapMng;
    pppModelSt *lpModel;
    pppShapeSt *lpShape;
    pppVsfSt *lpVsf;
} pppEnvSt;

typedef void (*PPPCALC)();
typedef void (*PPPDELT)();
typedef void (*PPPDRAW)();
typedef void (*PPPINI)();
typedef void (*PPPSTA)();
typedef void (*PPPEND)();
typedef void (*PPPCON)();
typedef void (*PPPCON2)();
typedef void (*PPPDES)();
typedef void (*PPPUSRFUNC)();

typedef struct { /* 0x8 */
    word pdtn;
    word valoff;
} pppParamPObj;

extern pppMngSt *ppvMng;
extern pppEnvSt *ppvEnv;
extern pppPObject *ppvPObj;
extern sceVu0FMATRIX ppvParMatrix;
extern sceVu0FMATRIX ppvCameraMatrix;
extern sceVu0FMATRIX ppvCameraMatrixOld;
extern sceVu0FMATRIX ppvCameraMatrixInv;
extern sceVu0FVECTOR ppvEye;
extern sceVu0FVECTOR ppvAt;
extern sceVu0FVECTOR ppvEyeOld;
extern sceVu0FVECTOR ppvAtOld;
extern float ppvFov;
extern sceVu0FMATRIX ppvWorldMatrix;
extern sceVu0FMATRIX ppvWorldMatrixWood;
extern sceVu0FMATRIX ppvScreenMatrix;
extern sceVu0FMATRIX ppvSWMatrix;
extern sceVu0FMATRIX ppvSWMatrixWood;
extern sceVu0FMATRIX ppvLightMatrix;
extern sceVu0FMATRIX ppvColorMatrix;
extern sceVu0FMATRIX ppvSCMatrix;
extern sceVu0FMATRIX ppvUnitMatrix;
extern sceVu0FVECTOR ppvZeroVector;
extern sceVu0FMATRIX *ppvlpDMatrix;
extern sceVu0FMATRIX *ppvlpCMatrix;
extern BOOL ppvSysStopPartF;
extern BOOL ppvUserStopPartF;
extern PPPUSRFUNC *ppvHookFuncTbl;
extern u_long128 *ppvCurPrimp;
extern int ppvCurPrimpLen;
extern u_long128 *ppvPrimp;
extern int ppvPrimpLen;
extern int ppvEmptyLoop;
extern sceVu0FVECTOR ppvParLoc;
extern sceVu0FVECTOR ppvParAng;
extern sceVu0FVECTOR ppvParScl;
extern pppSVECTOR *ppvVertex;
extern pppSVECTOR *ppvNormal;
extern long128 ppvVNWork[2048];
extern int ppvchgmem;

pppPObject *pppCreatePObject(pppMngSt *mng, pppPDataVal *pdv0);
void pppDeletePObject(pppPObject *pobj);
void pppAllFreePObject(pppMngSt *mng);
void pppNormalize(float *v0, float *v1);
void pppSetMatrix(pppMngSt *mng);
BOOL pppStartPart(pppMngSt *mng, long *lpdt, BOOL callInitFuncf);
void pppInitPdt(long *lpdt, pppProg *progtbl);
void pppMovePdt(long *lpdt, int offset);
BOOL pppRunPartExec(pppMngSt *mng);
BOOL pppRunPart(pppMngSt *mng, BOOL drawf);
BOOL pppRunPartImpotent(pppMngSt *mng);

/* Macros for the VU0 inline asm many libppp units share (the ref keeps no macros; the names are ours). */

/* v.xyz *= s (VU0 macro mode) */
#define SCALE_VECTOR_XYZ(v, s)                  \
    __asm__ __volatile__("qmtc2.ni %1, $vf9\n"  \
                         "\tlqc2 $vf10, 0(%0)\n" \
                         "\tvmulx.xyz $vf10, $vf10, $vf9x\n" \
                         "\tsqc2 $vf10, 0(%0)"   \
                         : : "r"(v), "r"(s) : "memory")

/* r = random float in [0, 1) from the VU0 random unit (R register): xor R with -1, five rounds of
   vrxor/vrnext, then add -1.0 (vrnext yields [1, 2)). r must be a float lvalue. */
#define PPP_RAND_F(r)                                    \
    __asm__ __volatile__("addi $8, $0, -1\n"             \
                         "\tqmtc2.ni $8, $vf2\n"         \
                         "\tvrxor $R, $vf2x\n"           \
                         "\tvrnext.x $vf1, $R\n"         \
                         "\tvrxor $R, $vf2x\n"           \
                         "\tvrnext.x $vf1, $R\n"         \
                         "\tvrxor $R, $vf2x\n"           \
                         "\tvrnext.x $vf1, $R\n"         \
                         "\tvrxor $R, $vf2x\n"           \
                         "\tvrnext.x $vf1, $R\n"         \
                         "\tvrxor $R, $vf2x\n"           \
                         "\tvrnext.x $vf1, $R\n"         \
                         "\tvitof0.x $vf2, $vf2\n"       \
                         "\tvadd.x $vf1, $vf1, $vf2\n"   \
                         "\tqmfc2.ni %0, $vf1"           \
                         : "=r"(r) : : "$8")

/* PARTIAL: added for System/Graphic/Effect/libppp/eiProg/pppMoveLoop */
extern int ppvMonochrome;
void pppMemClear(void *dis, int bytes);
/* end PARTIAL pppMoveLoop */

/* PARTIAL: added for System/Graphic/Effect/libppp/eiProg/pppRandFloat */
extern long128 ppvDbgTemp[1];
/* end PARTIAL pppRandFloat */

extern sceVu0FVECTOR *ppvReferencePosList;
extern int ppvReferencePosNum;
/* end PARTIAL pppRyjMegaBirthUserCtrl */

/* PARTIAL: added for System/Graphic/Effect/libppp/eiProg/pppDrawShape */
typedef struct tagOANM_SEQ { /* 0x8 */
    short sha;
    short wait;
    char flag;
    char res[3];
} OANM_SEQ;

typedef struct tagOANM_HEADER { /* 0x18 */
    char id;
    char ver;
    short flag;
    short shc;
    short seqc;
    short x;
    short y;
    short res;
    u_short size;
    OANM_SEQ seq[1];
} OANM_HEADER;

/* end PARTIAL pppDrawShape */

/* libgraph (GIF tags and GS registers as plain 64-bit words) */
typedef struct { /* 0x60 */
    u_long giftag0[2];
    u_long bitbltbuf;
    u_long bitbltbufaddr;
    u_long trxpos;
    u_long trxposaddr;
    u_long trxreg;
    u_long trxregaddr;
    u_long trxdir;
    u_long trxdiraddr;
    u_long giftag1[2];
} sceGsLoadImage;

int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w,
                         short h);
void op_ot_add_before(u_long128 *packet, int qsize, int otz, int pri);
void op_ot_add(u_long128 *packet, int qsize, int otz, int pri); /* PARTIAL: added for System/Graphic/Effect/libppp/keProg/pppKeShpDtt */

/* PARTIAL: added for System/Graphic/Effect/libppp/keProg/pppKeTkFade */
void *op_spr_alloc(word mem);
void op_spr_free(word mem);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
void FlushCache(int operation);
/* end PARTIAL pppKeTkFade */

#endif /* SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPPART_H */
