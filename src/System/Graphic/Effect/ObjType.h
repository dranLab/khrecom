// PARTIAL: split out of System/Graphic/Effect/EffectMan.h for System/Graphic/Effect/effect.h (original header unknown)
/* eObjType and eObjBit (namespace ObjType) come from one header of the original: its .mdebug defines eObjBit right after
   eObjType in all 186 objects that have them, also in SceneEnv.cpp (no CEffectMan there) and EffectMan.cpp (CSceneEnv
   much later), against the ref owners EffectMan.h and SceneEnv.h. */
#ifndef SYSTEM_GRAPHIC_EFFECT_OBJTYPE_H
#define SYSTEM_GRAPHIC_EFFECT_OBJTYPE_H

namespace ObjType {
enum eObjType {
    OBJ_TYPE_NONE = 0,
    OBJ_TYPE_PLAYER = 1,
    OBJ_TYPE_ENEMY = 2,
    OBJ_TYPE_GIMMICK = 3,
    OBJ_TYPE_AVATAR = 4,
    OBJ_TYPE_BULLET = 5,
    OBJ_TYPE_PRIZE = 6,
    OBJ_TYPE_DOOR_RU = 7,
    OBJ_TYPE_DOOR_RD = 8,
    OBJ_TYPE_DOOR_LD = 9,
    OBJ_TYPE_DOOR_LU = 10,
    OBJ_TYPE_MAP = 11,
    OBJ_TYPE_BG = 12,
    OBJ_TYPE_ATEL = 13,
    OBJ_TYPE_FUKIDASI = 14,
    OBJ_TYPE_CAMERA = 15,
    OBJ_TYPE_2D = 16,
    OBJ_TYPE_FRIEND = 17,
    OBJ_TYPE_ENCOUNT = 30,
    OBJ_TYPE_STILL_SCR = 31,
    OBJ_TYPE_MAX = 32
};

enum eObjBit {
    OBJ_BIT_CLEAR = 0,
    OBJ_BIT_NONE = 1,
    OBJ_BIT_PLAYER = 2,
    OBJ_BIT_FRIEND = 131072,
    OBJ_BIT_ENEMY = 4,
    OBJ_BIT_GIMMICK = 8,
    OBJ_BIT_AVATAR = 16,
    OBJ_BIT_BULLET = 32,
    OBJ_BIT_PRIZE = 64,
    OBJ_BIT_DOOR_RU = 128,
    OBJ_BIT_DOOR_RD = 256,
    OBJ_BIT_DOOR_LD = 512,
    OBJ_BIT_DOOR_LU = 1024,
    OBJ_BIT_MAP = 2048,
    OBJ_BIT_BG = 4096,
    OBJ_BIT_ATEL = 8192,
    OBJ_BIT_FUKIDASI = 16384,
    OBJ_BIT_CAMERA = 32768,
    OBJ_BIT_2D = 65536,
    OBJ_BIT_ENCOUNT = 1073741824,
    /* the enum is 8 bytes (0x80000000 and -1 together need a 64-bit type): 0x80000000 and 0xFFFEFFFF are
       positive (the debug info prints them truncated to 32 bits) */
    OBJ_BIT_STILL_SCR = 0x80000000L,
    OBJ_BIT_DOOR = 1920,
    OBJ_BIT_ALL = 0xFFFEFFFFL,
    OBJ_BIT_TRUE_ALL = -1
};
} // namespace ObjType

#endif /* SYSTEM_GRAPHIC_EFFECT_OBJTYPE_H */
