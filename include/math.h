#ifndef MATH_H
#define MATH_H

/* The C library's math functions that the game links (SN Systems libc), with the standard
 * signatures. PARTIAL: only what decompiled code uses so far. */

#ifdef __cplusplus
extern "C" {
#endif

double atan(double x);
float atan2f(float y, float x);
float cosf(float x);
float sinf(float x);
float fmodf(float x, float y);

#ifdef __cplusplus
}
#endif

#endif /* MATH_H */
