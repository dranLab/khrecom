#ifndef SYSTEM_GRAPHIC_2D_2DDEF_H
#define SYSTEM_GRAPHIC_2D_2DDEF_H

/* The original's System/Graphic/2d/2DDef.h (no ref file; the .mdebug names it): the 2D data formats (sprite,
 * sequence, layout), SprPrim and SeqControl, always together and in this order in the original's 165 includers.
 * SeqControl's constructor is on its original lines (2DDef.h:215-218 in the C2DSeqCtrl constructors). */

#include "khtypes.h"
#include "System/Graphic/Gprim.h" /* CPolyGT4ST (SprPrim), FMATRIX/FVECTOR (SeqControl) */

namespace D2 {

enum D2BASE_TYPE {
    D2BASE_TYPE_SPR = 0,
    D2BASE_TYPE_SEQ = 0,
    D2BASE_TYPE_LAY = 0x40000000,
    D2BASE_TYPE_CHK = -0x40000000
};

struct SPR_HEADER {
    unsigned char id[4];
    USHORT version;
    unsigned char padding[2];
    UINT parts_max;   /* 0x08 */
    UINT parts_ofs;   /* 0x0c */
    UINT group_max;   /* 0x10 */
    UINT group_ofs;   /* 0x14 */
    UINT sprite_max;  /* 0x18 */
    UINT sprite_ofs;  /* 0x1c */
};

struct SPR_PARTS {
    UINT palette;
    UINT u0;
    UINT v0;
    UINT u1;
    UINT v1;
    FLOAT s_scroll;
    FLOAT t_scroll;
    BYTE r0;
    BYTE g0;
    BYTE b0;
    BYTE a0;
    BYTE r1;
    BYTE g1;
    BYTE b1;
    BYTE a1;
    BYTE r2;
    BYTE g2;
    BYTE b2;
    BYTE a2;
    BYTE r3;
    BYTE g3;
    BYTE b3;
    BYTE a3;
};

struct SPR_GROUP {
    INT x0;
    INT y0;
    INT x1;
    INT y1;
    UINT parts_id;
};

struct SPR_SPRITE {
    USHORT pos;
    USHORT max;
};

struct SEQ_HEADER2 {
    UINT animation_max;
    UINT animation_ofs;
    UINT sequence_max;
    UINT sequence_ofs;
};

struct SEQ_STATUS {
    UINT curve_disable : 1;
    UINT active : 1;
    UINT bilinear_disable : 1;
    UINT sway_lag : 1;
    UINT sway_disable : 1;
    UINT rotate_disable : 1;
    UINT scale_disable : 1;
    UINT color_stop : 1;
    UINT rotate_stop : 1;
    UINT scale_stop : 1;
    UINT color_disable : 1;
    UINT sway_stop : 1;
    UINT base_stop : 1;
    UINT ofs_stop : 1;
    UINT ofs_disable : 1;
    UINT last_cut : 1;
    UINT base_disable : 1;
    UINT base_ofs_disable : 1;
    UINT pos_disable : 1;
    UINT tag : 1;
};

struct SEQ_ANIMATION {
    SEQ_STATUS status;
    INT sprite_id;
    int time[2];
    int x_base[2];
    int y_base[2];
    int x_ofs[2];
    int y_ofs[2];
    float x_rotate[2];
    float y_rotate[2];
    float z_rotate[2];
    float scale[2];
    float scale_x[2];
    float scale_y[2];
    float curve[2][2];
    float x_sway[2];
    float y_sway[2];
    USHORT x_sway_count;
    USHORT y_sway_count;
    UINT alpha_blend;
    struct {
        BYTE r;
        BYTE g;
        BYTE b;
        BYTE a;
    } color[2];
};

struct SEQ_SEQUENCE {
    USHORT pos;
    USHORT max;
    USHORT loop;
    USHORT bilinear_disable : 1;
    USHORT ablend_disable : 1;
    USHORT rotate_disable : 1;
    USHORT scale_disable : 1;
    USHORT color_disable : 1;
    USHORT scroll_disable : 1;
    USHORT pos_disable : 1;
    USHORT active_disable : 1;
    USHORT curve_disable : 1;
    USHORT sway_disable : 1;
    UINT frame;
    UINT end;
    INT x;
    INT y;
    INT size;
    INT cr;
    INT ex;
};

struct SEQ_PARAM {
    FLOAT fTimeOffset;
    SHORT posOffsetX;
    SHORT posOffsetY;
};

struct LAY_HEADER {
    unsigned char id[4];
    USHORT version;
    char padding[2];
    UINT screen_max;
    UINT screen_ofs;
    UINT layout_max;
    UINT layout_ofs;
    UINT sequence_unit_max;
    UINT sequence_unit_ofs;
};

struct LAY_SCREEN {
    UINT image_unit;
    UINT sequence_unit;
    UINT sequence_id;
    INT time;
    INT x;
    INT y;
};

struct LAY_LAYOUT {
    USHORT pos;
    USHORT max;
    int ex[4];
};

struct LAY_SEQUENCE_UNIT {
    UINT ofs;
};

struct SprPrim {
    SPR_GROUP* pSprGroupe;
    SPR_PARTS* pSprParts;
    CPolyGT4ST polyGT4;
};

struct SeqControl {
    FMATRIX matrix;                 /* 0x000 */
    FMATRIX parentMatrix;           /* 0x040 */
    FMATRIX controlMatrix;          /* 0x080 */
    FVECTOR parentColor;            /* 0x0c0 */
    FVECTOR controlColor;           /* 0x0d0 */
    FVECTOR vPos;                   /* 0x0e0 */
    FVECTOR vRot;                   /* 0x0f0 */
    FVECTOR vScl;                   /* 0x100 */
    FVECTOR vCol;                   /* 0x110 */
    SeqControl* pParentSeqControl;  /* 0x120 */
    CHAR fgColor;                   /* 0x124 */
    CHAR fgBilinear;                /* 0x125 */
    CHAR fgFntScale;                /* 0x126 */
    CHAR fg3D;                      /* 0x127 */

    /* the constructor: its scopes (SeqControl this, FMATRIX::init, five FVECTOR inlines) and 2DDef.h:215-218 in both
     * C2DSeqCtrl constructors; the statement order before/after those lines is the matched code's */
#line 213
    SeqControl() {
        matrix.init();
        parentMatrix.m[3][3] = 0.0f;
        controlMatrix.m[3][3] = 0.0f;
        pParentSeqControl = NULL;
        fgColor = fgBilinear = fgFntScale = fg3D = 0;
        parentColor.setAll(1.0f);
        controlColor.setAll(1.0f);
        vPos.init0();
        vScl.set(1.0f, 1.0f, 1.0f, 0.0f);
        vRot.zero();
        vCol.setAll(1.0f);
    }
};

}  // namespace D2

#endif /* SYSTEM_GRAPHIC_2D_2DDEF_H */
