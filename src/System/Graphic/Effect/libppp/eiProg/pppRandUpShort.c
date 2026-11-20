#include "pppRandUpShort.h"
#include "System/Graphic/Effect/libppp/partMng.h"

void pppRandUpShort(pppPObject *pobj, PRandUpShort *p, pppCtrlTable *ctbl) {
    VRandUpShort *v;
    short *av;
    float r0;
    float r1;

    if (ppvUserStopPartF != 0) {
        return;
    }
    if (ppvMng->bFlagStop || ppvMng->bBoolSlow) {
        return;
    }

    if (pobj->time == 0) {
        PPP_RAND_F(r0);
        if (p->rct) {
            PPP_RAND_F(r1);
            r0 = (r0 + r1) * 0.5f;
        }
        v = (VRandUpShort *)&pobj->val[ctbl->useVal[0]];
        v->r0 = r0;
    } else {
        if (p->cdt.time != pobj->time) {
            return;
        }
        v = (VRandUpShort *)&pobj->val[ctbl->useVal[0]];
    }

    if (p->pvoff != -1) {
        av = (short *)&pobj->val[p->pvoff];
    } else {
        av = (short *)ppvDbgTemp;
    }
    *av += (int)(p->rw * v->r0);
}
