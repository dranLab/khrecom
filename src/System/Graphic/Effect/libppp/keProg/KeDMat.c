/* System/Graphic/Effect/libppp/keProg/KeDMat.c: the Ke draw matrices (a data-only unit). */
#include "KeDMat.h"

/* .bss in the original, not COMMON (initialized into .bss so that gcc emits them in definition order, as in
   global_w.c). */
sceVu0FMATRIX KeDMat __attribute__((section(".bss"))) = {0};
sceVu0FMATRIX KeMatPht __attribute__((section(".bss"))) = {0};
// SOURCE DATA: .bss
