#ifndef __SVPWM_H
#define __SVPWM_H
#include "arm_math.h"
#include <stdbool.h>
#include "config.h"
#define rad60 PI/3
#define SQRT3 1.73205080756887729353
#define deg2rad(a) (PI * (a) / 180)
#define rad2deg(a) (180 * (a) / PI)
#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

void svpwm(float phi, float d, float q, float *d_u, float *d_v, float *d_w);

#endif

