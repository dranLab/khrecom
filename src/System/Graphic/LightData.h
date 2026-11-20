/* The light data structs. The original's .mdebug proves they had a header of their own: in every unit that has
 * them (73) the seven types are contiguous in this order; in 72 of those units LightUnit.h's types follow directly
 * (LightUnit.h included this header near its top: its own line markers start at 53), and System/Graphic/Gprim.cpp
 * has the block without LightUnit.h's types (included directly, after Camera.h, before math.h/Math3D.h). The
 * .mdebug doesn't record the header's name (it has no inline functions, so no file record): the file name is ours
 * (user decision 2026-11-20). Layouts and names from the ref (types.h). */
#ifndef SYSTEM_GRAPHIC_LIGHTDATA_H
#define SYSTEM_GRAPHIC_LIGHTDATA_H

#include "khtypes.h"
#include "System/Coord.h"

struct POINTLIGHT_OLD {
    FVECTOR pos;
    FVECTOR col;
    FLOAT start;
    FLOAT end;
    INT dum1;
    INT inUse;
};

struct POINTLIGHT {
    FVECTOR pos;
    FVECTOR col;
    FLOAT start;
    FLOAT end;
    USHORT nType;
    USHORT nPad;
    INT inUse;
    FVECTOR pos1;
};

struct AMBIENTLIGHT {
    FVECTOR col;
};

struct INFINITELIGHT {
    FVECTOR dir;
    FVECTOR col;
};

struct SPOTLIGHT {
    FVECTOR pos;
    FVECTOR col;
};

struct ALF_DATA {
    USHORT infinite_suu;
    USHORT nVer;
    USHORT point_suu;
    USHORT nPad0;
    USHORT spot_suu;
    USHORT nPad1;
    INT dum0;
};

struct LIGHTDATA {
    INT infinite_suu;
    INT point_suu;
    INT spot_suu;
    INT dum0;
    INFINITELIGHT* infinite;
    POINTLIGHT* point;
    SPOTLIGHT* spot;
    AMBIENTLIGHT* ambient;
    void set(const ALF_DATA* pData);
};

#endif
