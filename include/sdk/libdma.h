/* libdma.h / eestruct.h (Sony EE SDK): the DMA channel types, layout as src/lib/libdma.c. The ref has no owner for
   them (draw_w.h, a libppp unit, lists tD_CHCR and sceDmaChan; tD_CHCR's stab is in 461 units, sceDmaChan's in 458:
   SDK headers). Only the types: the units declare the functions they call themselves. */
#ifndef SDK_LIBDMA_H
#define SDK_LIBDMA_H

typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;

typedef struct {
    tD_CHCR chcr;
    unsigned int p0[3];
    void* madr;
    unsigned int p1[3];
    unsigned int qwc;
    unsigned int p2[3];
    void* tadr;
    unsigned int p3[3];
    void* as0;
    unsigned int p4[3];
    void* as1;
    unsigned int p5[3];
    unsigned int p6[4];
    unsigned int p7[4];
    void* sadr;
    unsigned int p8[3];
} sceDmaChan;

#endif /* SDK_LIBDMA_H */
