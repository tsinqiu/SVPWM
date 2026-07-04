#ifndef __CONTROL_H
#define __CONTROL_H
#include "stm32f4xx.h"                  // Device header

typedef struct
{
    uint16_t CcrA;
    uint16_t CcrB;
    uint16_t CcrC;
} SVPWM_OutTypeDef;

// SVPWM函数声明
void SVPWM_Calc(float Ualpha, float Ubeta, uint16_t PwmPeriod, SVPWM_OutTypeDef* pSVPWM_Out);

// 软启动状态枚举
typedef enum {
    SOFT_START_IDLE = 0,      // 空闲状态
    SOFT_START_RUNNING,       // 软启动进行中
    SOFT_START_COMPLETE,      // 软启动完成
    SOFT_START_ERROR         // 软启动错误
} SoftStart_State;

// 软启动控制结构体
typedef struct {
    SoftStart_State state;    // 软启动状态
    uint32_t counter;         // 计数器
    uint32_t duration_ms;     // 软启动持续时间(ms)
    float start_duty;         // 起始占空比
    float target_duty;        // 目标占空比
    float current_duty;       // 当前占空比
    uint8_t enable_pid;       // 是否启用PID控制
} SoftStart_HandleTypeDef;

extern SoftStart_HandleTypeDef hSoftStart;

extern float cos_val;

#endif

