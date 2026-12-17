/* newlib libm/math/s_infconst.c: infinity as a constant value, used for HUGE_VAL (a data-only object). */
#include "../fdlibm.h"

union __dmath {
    __uint32_t i[2];
    double d;
};

/* little-endian: the low word first */
const union __dmath __infinity = { { 0, 0x7ff00000 } };
// SOURCE DATA: .rodata
