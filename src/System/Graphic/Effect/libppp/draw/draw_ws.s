# System/Graphic/Effect/libppp/draw/draw_ws.s: the effect library's ordering table (hand-written assembly: the
# .mdebug names draw_ws.s; its symbols are plain global labels, NOTYPE with size 0).
#
# op_otz_init initialises 0x121 quadwords from ow_ot_before (0x100 + 0x1000 + 0x110 bytes). The 0x200 bytes before
# ow_ot_before have no label and no reference: a C object compiled with -g has no unnamed .bss, so they are this
# file's, not draw_w.c's (tools/split_objects.py).

    .section .bss, "wa"
    .align  4

    .space  0x200

    .globl  ow_ot_before
ow_ot_before:
    .space  0x100

    .globl  ow_ot
ow_ot:
    .space  0x1000

    .globl  ow_ot_after
ow_ot_after:
    .space  0x300

# SOURCE DATA: .bss
