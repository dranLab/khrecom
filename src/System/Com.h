// System/Com.h: the original's common inlines (System/Com.h, used by about 136 objects). The ref has no such file (no
// types are defined in it); its inlines and their lines come from the original's .mdebug line markers, the names are
// ours (LIMIT_RANGE's and its parameters' from its weak copies, TEST_FLAG's flag, MODIFY_FLAG's bit and LIMIT_PI's r
// from the callers' .mdebug locals). TEST_FLAG and MODIFY_FLAG are templates: the callers' `flag` is `unsigned int`, not
// UINT, and an instantiated inline lacks the end-of-function jumps of a plain one (BodyCollision detect's loop rotation
// counts them). An inline starts on the line of its parameter setup where the markers show one: 59-61 time
// conversions, 83-85 angles, 102-103 alignment, 111-113 a flag bit switched by a BOOL, 121-122 flags set and masked,
// 127-128 a flag test, 137-139 LIMIT_RANGE (not inline: weak copies in MinigameManager and DecknameEdit). The two-line
// inlines open their brace on the parameter line (121's markers) and close it on the body line (a '}' adds a marker).
#ifndef SYSTEM_COM_H
#define SYSTEM_COM_H

#include "khtypes.h"

extern INT VSYNC_TIMEQ; // System/MainApp

/* MATCH: VSYNC2TQ reads VSYNC_TIMEQ through a reference: loaded where used, and again after the calls (TaskMan's
   update, the Atel *_Anim handlers; the direct read moves the loads) */
#line 59
inline TIMEQ SEC2TQ(INT inSec) { return inSec * 3000; }
inline TIMEQ VSYNC2TQ(INT inVSync) { INT& r = VSYNC_TIMEQ; return inVSync * r; }
inline TIMEQ FRAME2TQ(INT inFrame) { return inFrame * 50; }

#line 83
inline FLOAT RAD2DEG(FLOAT r) { return r * 57.295776f; }
inline FLOAT DEG2RAD(FLOAT r) { return r * 0.017453292f; }
inline FLOAT LIMIT_PI(FLOAT r) { return (r < -3.1415927f) ? r + 6.2831855f : (r > 3.1415927f) ? r - 6.2831855f : r; }

#line 102
inline UINT ALIGN(UINT inValue, UINT inAlign) {
    return (inValue + (inAlign - 1)) & ~(inAlign - 1); }

#line 111
template <class T> inline void SET_FLAG_BIT(T& ioFlag, INT inBit, BOOL bOn) {
    if (bOn) ioFlag |= inBit;
    else ioFlag &= ~inBit;
}

#line 121
template <class T> inline void MODIFY_FLAG(T& ioFlag, UINT bit, UINT inMask) {
    ioFlag = (ioFlag | bit) & ~inMask; }

#line 127
template <class T> inline UINT TEST_FLAG(T flag, UINT inMask) {
    return flag & inMask; }

#line 137
template <class T> void LIMIT_RANGE(T& a, T min, T max) {
    if (a > max) a = max;
    else if (a < min) a = min;
}

#endif /* SYSTEM_COM_H */
