#ifndef __FILTER_H
#define __FILTER_H

#include "stm32f4xx.h"

/*综合滤波：使用中值+低通*/
float Comprehensive_Filter(float new_value);

/* 一阶低通滤波器 */
float Filter_FirstOrder(float input, float alpha);

/* 二阶低通滤波器 */
float Filter_SecondOrder(float input, float cutoff_hz, float sample_hz);

/* 中值滤波器 */
float Filter_Median(float input, int window_size);

/* 工具函数 */
float Filter_GetAlpha(float cutoff_hz, float sample_hz);


/*卡尔曼滤波*/
typedef struct {
    float Q;             // 过程噪声
    float R;             // 测量噪声
    float P;             // 误差协方差
    float K;             // 卡尔曼增益
    float last_estimate; // 上次估计值
} KalmanFilter;

/*
使用示例
KalmanFilter voltage_kf;
Kalman_Init(&voltage_kf, 0.001f, 20.0f);
float filtered = Kalman_Filter(&voltage_kf, voltage);
*/
#endif
