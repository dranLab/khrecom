
#ifndef SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPFUNCTBL_H
#define SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPFUNCTBL_H

typedef struct { /* 0x28 */
    char *progName;
    void *calcFunc;
    void *deltFunc;
    void *drawFunc;
    void *iniFunc;
    void *staFunc;
    void *endFunc;
    void *conFunc;
    void *con2Func;
    void *desFunc;
} pppProg;

extern pppProg pppProgTbl[0];

#endif /* SYSTEM_GRAPHIC_EFFECT_LIBPPP_PPPFUNCTBL_H */
