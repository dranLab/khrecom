/* newlib libm/common/s_lib_ver.c: define and initialize _LIB_VERSION (a data-only object). */
#include "../fdlibm.h"

#ifdef _POSIX_MODE
const __fdlibm_version __fdlib_version = __fdlibm_posix;
#else
#ifdef _XOPEN_MODE
const __fdlibm_version __fdlib_version = __fdlibm_xopen;
#else
#ifdef _SVID3_MODE
const __fdlibm_version __fdlib_version = __fdlibm_svid;
#else /* default _IEEE_MODE */
const __fdlibm_version __fdlib_version = __fdlibm_ieee;
#endif
#endif
#endif
// SOURCE DATA: .rodata
