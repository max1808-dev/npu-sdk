#ifndef __BASIC_BIAS_H__
#define __BASIC_BIAS_H__

#include "config_data.h"

extern uint32_t basic_bias[BASIC_OUT_CH];

//#define BASIC_OUT_CH 8

uint32_t basic_bias[BASIC_OUT_CH] = {
0x4240,
0x2d97,
0xffff75dd,
0x2fd,
0x47df,
0xffffe625,
0xffffe8fb,
0x374c,
};

#endif // __BASIC_BIAS_H__
