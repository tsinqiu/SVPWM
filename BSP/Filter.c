#include "filter.h"
#include <math.h>
#include "config.h"
#include <stdlib.h> // 需要包含此头文件以使用 qsort
#include <stdint.h>

/**
 * @brief 一阶低通滤波器（自动管理状态）
 * @param input: 当前输入值
 * @param alpha: 滤波系数 (0-1)，越大响应越快
 * @return 滤波后的输出值
 * 
 * 使用示例：
 * float filtered = Filter_FirstOrder(voltage, 0.1);
 */
 #define MEDIAN_SIZE 9   // 中值滤波窗口大小
 
 // 中值滤波函数（去除尖峰干扰）
float Median_Filter(float new_value)
{
    static float buffer[MEDIAN_SIZE] = {0};
    static uint8_t index = 0;
    float sorted[MEDIAN_SIZE];
    
    // 更新缓存
    buffer[index] = new_value;
    index = (index + 1) % MEDIAN_SIZE;
    
    // 复制到排序数组
    for(int i = 0; i < MEDIAN_SIZE; i++)
    {
        sorted[i] = buffer[i];
    }
    
    // 简单冒泡排序
    for(int i = 0; i < MEDIAN_SIZE - 1; i++)
    {
        for(int j = 0; j < MEDIAN_SIZE - 1 - i; j++)
        {
            if(sorted[j] > sorted[j + 1])
            {
                float temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    
    // 返回中值
    return sorted[MEDIAN_SIZE / 2];
}

// 一阶低通滤波器
float LowPass_Filter(float new_value, float cutoff_freq, float sample_freq)
{
    static float last_output = 0;
    static uint8_t first_run = 1;
    
    if(first_run)
    {
        last_output = new_value;
        first_run = 0;
        return last_output;
    }
    
    // 计算滤波系数
    float RC = 1.0f / (2.0f * 3.14159f * cutoff_freq);
    float dt = 1.0f / sample_freq;
    float alpha = dt / (RC + dt);
    
    // 低通滤波
    last_output = alpha * new_value + (1.0f - alpha) * last_output;
    
    return last_output;
}

// 综合滤波函数（推荐使用）
float Comprehensive_Filter(float new_value)
{
    // 第一步：中值滤波去除尖峰
    float median_filtered = Median_Filter(new_value);
    
    // 第二步：低通滤波平滑信号
    // 截止频率2Hz，采样频率50Hz（根据你的实际采样率调整）
    float smooth_filtered = LowPass_Filter(median_filtered, 20.0f, 500.0f);
    
    return smooth_filtered;
}
float Filter_FirstOrder(float input, float alpha)
{
    static float last_output = 0;
    static uint8_t first_run = 1;
    
    // 第一次运行时，直接使用输入值
    if (first_run) {
        first_run = 0;
        last_output = input;
        return input;
    }
    
    // 一阶低通滤波公式
    last_output = alpha * input + (1.0f - alpha) * last_output;
    return last_output;
}



/**
 * @brief 二阶低通滤波器（自动管理状态）
 * @param input: 当前输入值
 * @param cutoff_hz: 截止频率 (Hz)
 * @param sample_hz: 采样频率 (Hz)
 * @return 滤波后的输出值
 * 
 * 使用示例：
 * float filtered = Filter_SecondOrder(voltage, 50, 20000);
 */
float Filter_SecondOrder(float input, float cutoff_hz, float sample_hz)
{
    static float x1 = 0, x2 = 0;
    static float y1 = 0, y2 = 0;
    static float last_cutoff = 0;
    static float b0, b1, b2, a1, a2;
    static uint8_t first_run = 1;
    
    // 第一次运行或截止频率改变时，计算系数
    if (first_run || last_cutoff != cutoff_hz) {
        float wc = 2.0f * PI * cutoff_hz / sample_hz;
        float cos_wc = cosf(wc);
        float sin_wc = sinf(wc);
        float alpha = sin_wc / 1.414f;  // Q = 0.707
        
        b0 = (1.0f - cos_wc) / 2.0f;
        b1 = 1.0f - cos_wc;
        b2 = b0;
        float a0 = 1.0f + alpha;
        a1 = -2.0f * cos_wc;
        a2 = 1.0f - alpha;
        
        b0 /= a0;
        b1 /= a0;
        b2 /= a0;
        a1 /= a0;
        a2 /= a0;
        
        last_cutoff = cutoff_hz;
        
        if (first_run) {
            first_run = 0;
            x1 = x2 = input;
            y1 = y2 = input;
        }
    }
    
    // 计算输出
    float output = b0 * input + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
    
    // 更新历史值
    x2 = x1;
    x1 = input;
    y2 = y1;
    y1 = output;
    
    return output;
}

/**
 * @brief 中值滤波器（自动管理缓冲区）
 * @param input: 当前输入值
 * @param window_size: 窗口大小 (3-49)
 * @return 中值
 * 
 * 使用示例：
 * float filtered = Filter_Median(voltage, 5);
 */

// qsort 所需的比较函数
int compare_floats(const void *a, const void *b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}

float Filter_Median(float input, int window_size)
{
    // 缓冲区大小应至少为最大窗口大小
    static float buffer[99]; 
    static int index = 0;
    static uint8_t first_run = 1;

    // 限制窗口大小
    if (window_size < 3) window_size = 3;
    if (window_size > 99) window_size =99;

    // 临时数组，用于排序
    float temp[99];

    // 第一次运行时，填充缓冲区
    if (first_run) {
        first_run = 0;
        for (int i = 0; i < window_size; i++) {
            buffer[i] = input;
        }
    }

    // 存入新数据
    buffer[index] = input;
    index = (index + 1) % window_size;

    // 复制数据到临时数组
    for (int i = 0; i < window_size; i++) {
        temp[i] = buffer[i];
    }

    // 使用 qsort 进行高效排序
    qsort(temp, window_size, sizeof(float), compare_floats);

    // 返回中值
    return temp[window_size / 2];
}

/**
 * @brief 根据截止频率计算alpha系数
 * @param cutoff_hz: 截止频率 (Hz)
 * @param sample_hz: 采样频率 (Hz)
 * @return alpha系数
 */
float Filter_GetAlpha(float cutoff_hz, float sample_hz)
{
    float dt = 1.0f / sample_hz;
    float rc = 1.0f / (2.0f * PI * cutoff_hz);
    return dt / (rc + dt);
}



/*卡尔曼滤波*----------------------------------------*/
void Kalman_Init(KalmanFilter* kf, float Q, float R) {
    kf->Q = Q;
    kf->R = R;
    kf->P = 1.0f;
    kf->K = 0.0f;
    kf->last_estimate = 0.0f;
}

// 滤波
float Kalman_Filter(KalmanFilter* kf, float measurement) {
    // 预测
    float P_predict = kf->P + kf->Q;
    
    // 更新
    kf->K = P_predict / (P_predict + kf->R);
    float estimate = kf->last_estimate + kf->K * (measurement - kf->last_estimate);
    kf->P = (1.0f - kf->K) * P_predict;
    
    kf->last_estimate = estimate;
    return estimate;
}

