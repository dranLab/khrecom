/* SCE's MMI memcmp (newlib's memcmp.c interface) and libsn's frame-table registration (sn_reg_frame/sn_dereg_frame) */
#include "include_asm.h"

typedef unsigned int size_t;

/* libgcc frame.h's struct object: the registration record handed to __register_frame_info_table */
struct object {
    void *pc_begin;
    void *pc_end;
    struct dwarf_fde *fde_begin;
    struct dwarf_fde **fde_array;
    size_t count;
    struct object *next;
};

static struct object object;

/* Hand-written: SCE's MMI quadword compare (pxor/pcpyud), the family of memchr/strlen. ee-gcc 2.95.3's
   __builtin_pxor/__builtin_pcpyud plus register asm("$8")/("$10") variables (no por copies) reach 11 of 40 lines,
   but the original's pcpyud reads a3, the live `n < 32` loop flag, as its ignored rt operand: no C value can be both
   (an uninitialised operand conflicts with the live flag), and the loop flag tests the count before its decrement,
   s1 is advanced before the test with the undo in the bnezl slot and s2 by movz: hand-scheduled. tried: newlib's
   while/do/for loop forms, an early flag, cmov and increment placements, goto layouts, tools/permuter.py 15 min
   (42902 candidates, no gain); draft in build/progress/lib-nodebug-memcmp.md */
INCLUDE_ASM("asm/SLUS_217.99/nonmatchings/lib/nodebug/memcmp", memcmp);

/* Hand-written: a tail jump to __register_frame_info_table(sn_frame_table, &object) (gcc 2.95 emits no
   sibling calls), followed by a nop */
INCLUDE_ASM("asm/SLUS_217.99/nonmatchings/lib/nodebug/memcmp", sn_reg_frame);

/* Hand-written: a tail jump to __deregister_frame_info(sn_frame_table) */
INCLUDE_ASM("asm/SLUS_217.99/nonmatchings/lib/nodebug/memcmp", sn_dereg_frame);

/* Hand-written: a lone nop and the section padding up to .data */
INCLUDE_ASM("asm/SLUS_217.99/nonmatchings/lib/nodebug/memcmp", func_00392060);
// SOURCE DATA: .bss
