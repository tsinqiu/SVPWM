#ifndef __SOGI_H
#define __SOGI_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f4xx_hal.h"  


/* 锁相环配置参数 */
#define SOGI_PLL_SWITCHING_FREQ     1000.0f  // 1kHz开关频率
#define SOGI_PLL_SAMPLE_TIME        (1.0f/SOGI_PLL_SWITCHING_FREQ) // 采样周期
#define SOGI_PLL_NOMINAL_FREQ       50.0f     // 50Hz电网频率
#define SOGI_PLL_KP                 0.2f    // 比例增益
#define SOGI_PLL_KI                 0.0015f    // 频率上限(Hz)
	 #define SOGI_PLL_FREQ_MAX           55.0f     // 频率下限(Hz)
#define SOGI_PLL_FREQ_MIN           45.0f     // 频率下限(Hz)
#define SOGI_PLL_2PI                (2.0f*M_PI) // 2π值

/* SOGI滤波器系数 - 同相通道 */
#define SOGI_U_GAIN                 1.0f
#define SOGI_U_B0                   0.010982881827120f
#define SOGI_U_B1                   0.0f
#define SOGI_U_B2                   -0.010982881827120f
#define SOGI_U_A1                   -1.977790221205283f
#define SOGI_U_A2                   0.978034236345759f

/* SOGI滤波器系数 - 正交通道 */
#define SOGI_QU_GAIN                (1.0e-03f)
#define SOGI_QU_B0                  0.08625935215831610f
#define SOGI_QU_B1                  0.1725187043166322f
#define SOGI_QU_B2                  0.08625935215831610f
#define SOGI_QU_A1                  -1.977790221205283f
#define SOGI_QU_A2                  0.978034236345759f

#define M_PI 3.141592654f

/* 二阶离散传递函数系数结构体 */
typedef struct {
    float gain;     // 系统增益
    float B0, B1, B2; // 分子系数
    float A1, A2;   // 分母系数
} SOGI_CoefTypeDef;

/* 二阶离散传递函数状态结构体 */
typedef struct {
    float output;   // 当前输出
    float w0, w1, w2; // 状态变量
} SOGI_StateTypeDef;

/* SOGI-PLL主结构体 */
typedef struct {
    /* 信号分量 */
    float ac_u;     // 同相分量
    float ac_qu;    // 正交分量
    float u_d;      // d轴分量
    float u_q;      // q轴分量
    
    /* 相位信息 */
    float theta;    // 估计相位(rad)
    float cos_theta; // 相位余弦
    float sin_theta; // 相位正弦
    
    /* 频率信息 */
    float pll_freq; // PLL输出频率(Hz)
    
    /* 滤波器 */
    SOGI_CoefTypeDef  u_coef;   // 同相通道系数
    SOGI_StateTypeDef u_state;  // 同相通道状态
    SOGI_CoefTypeDef  qu_coef;  // 正交通道系数
    SOGI_StateTypeDef qu_state; // 正交通道状态
    
    /* 控制器参数 */
    float kp;       // 比例增益
    float ki;       // 积分增益
    float integrator; // 积分器状态
    
    /* 系统参数 */
    float sample_time;  // 采样时间(s)
    float nominal_freq; // 标称频率(Hz)
} SOGI_PLL_HandleTypeDef;

/* 函数原型 */
void SOGI_PLL_Init(SOGI_PLL_HandleTypeDef *hspll, float nominal_freq, float sample_time);
float SOGI_SecondOrderFilter(float input, SOGI_CoefTypeDef *coef, SOGI_StateTypeDef *state);
void SOGI_PLL_Process(SOGI_PLL_HandleTypeDef *hspll, float grid_voltage);

#ifdef __cplusplus
}
#endif

#endif /* __SOGI_PLL_H */





