/* System/Graphic/Effect/libppp/draw/draw_w.c: the draw library's work globals (a data-only unit). */
#include "draw_w.h"
#include "System/Graphic/Effect/libppp/partMng.h" /* sceGsLoadImage (libgraph) */

typedef u_long128 u_qword; /* the debug info's 16-byte "long long unsigned int" */

word ot_beki[16] = {
    0x0001, 0x0002, 0x0004, 0x0008, 0x0010, 0x0020, 0x0040, 0x0080,
    0x0100, 0x0200, 0x0400, 0x0800, 0x1000, 0x2000, 0x4000, 0x8000,
};

/* COMMON in the original: the linker placed them in its COMMON block (configure.py split_common). */
u_qword ow_dtag_mdv1[32];
u_qword ow_dtag_mdv1n[32];
word ow_mpg_qsize[32];
u_qword ow_dtag_shapev[16];

/* The unit's own .bss in the original, not COMMON (initialized into .bss so that gcc emits them in definition order,
   as global_w.c). The oa_dma* channel pointers are .sbss. */
OS_GS2_REGISTER os_gs2_register __attribute__((section(".bss"))) = {0};
OS_GS2_REGISTER os_gs2_register2 __attribute__((section(".bss"))) = {0};
OS_DEBUG_DRAW os_debug_draw __attribute__((section(".bss"))) = {0};
sceGsLoadImage ogs_loadimage __attribute__((section(".bss"))) = {0};
sceGsStoreImage ogs_storeimage __attribute__((section(".bss"))) = {0};
long ow_gs_zbuf __attribute__((section(".bss"))) = 0;
long ow_gs_zbuf2 __attribute__((section(".bss"))) = 0;
// SOURCE DATA: .data .bss
