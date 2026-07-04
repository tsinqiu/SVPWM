#include "sogi.h"
#include "arm_math.h" 		

/**
  * @brief  初始化SOGI-PLL
  * @param  hspll: SOGI-PLL句柄指针
  * @param  nominal_freq: 电网标称频率(Hz)
  * @param  sample_time: 采样时间(s)
  * @retval None
  */
extern uint8_t PLL_flag;

void SOGI_PLL_Init(SOGI_PLL_HandleTypeDef *hspll, float nominal_freq, float sample_time)
{
    /* 参数检查 */
    if(hspll == NULL) return;
    
    /* 初始化系统参数 */
    hspll->sample_time = sample_time;
    hspll->nominal_freq = nominal_freq;
    
    /* 初始化PLL控制器参数 */
    hspll->kp = SOGI_PLL_KP;
    hspll->ki = SOGI_PLL_KI;
    hspll->integrator = 0.0f;
    
    /* 初始化同相通道SOGI系数 */
    hspll->u_coef.gain = SOGI_U_GAIN;
    hspll->u_coef.B0 = SOGI_U_B0;
    hspll->u_coef.B1 = SOGI_U_B1;
    hspll->u_coef.B2 = SOGI_U_B2;
    hspll->u_coef.A1 = SOGI_U_A1;
    hspll->u_coef.A2 = SOGI_U_A2;
    
    /* 初始化正交通道SOGI系数 */
    hspll->qu_coef.gain = SOGI_QU_GAIN;
    hspll->qu_coef.B0 = SOGI_QU_B0;
    hspll->qu_coef.B1 = SOGI_QU_B1;
    hspll->qu_coef.B2 = SOGI_QU_B2;
    hspll->qu_coef.A1 = SOGI_QU_A1;
    hspll->qu_coef.A2 = SOGI_QU_A2;
    
    /* 初始化滤波器状态 */
    memset(&hspll->u_state, 0, sizeof(SOGI_StateTypeDef));
    memset(&hspll->qu_state, 0, sizeof(SOGI_StateTypeDef));
    
    /* 初始化相位和频率 */
    hspll->theta = 0.0f;
    hspll->pll_freq = nominal_freq;					//前馈
    hspll->cos_theta = arm_cos_f32(hspll->theta);
    hspll->sin_theta = arm_sin_f32(hspll->theta);
}

/**
  * @brief  二阶离散传递函数实现
  * @param  input: 输入信号
  * @param  coef: 滤波器系数指针
  * @param  state: 滤波器状态指针
  * @retval 滤波后的输出信号
  */
float SOGI_SecondOrderFilter(float input, SOGI_CoefTypeDef *coef, SOGI_StateTypeDef *state)
{
    /* 计算当前状态: w0 = input - A1*w1 - A2*w2 */
    state->w0 = input - coef->A1 * state->w1 - coef->A2 * state->w2;
    
    /* 计算输出: output = gain*(B0*w0 + B1*w1 + B2*w2) */
    state->output = coef->gain * (coef->B0 * state->w0 + 
                                 coef->B1 * state->w1 + 
                                 coef->B2 * state->w2);
    
    /* 更新状态变量 */
    state->w2 = state->w1;
    state->w1 = state->w0;
    
    return state->output;
}

/**
  * @brief  SOGI-PLL处理函数(应在每个采样周期调用)
  * @param  hspll: SOGI-PLL句柄指针
  * @param  grid_voltage: 电网电压采样值
  * @retval None
  */
void SOGI_PLL_Process(SOGI_PLL_HandleTypeDef *hspll, float grid_voltage)
{
    /* 1. SOGI处理 - 生成同相和正交分量 */
    hspll->ac_u = SOGI_SecondOrderFilter(grid_voltage, &hspll->u_coef, &hspll->u_state);
    hspll->ac_qu = SOGI_SecondOrderFilter(grid_voltage, &hspll->qu_coef, &hspll->qu_state);
    
    /* 2. Park变换 - αβ到dq坐标系转换 */
    hspll->u_d = hspll->ac_u * hspll->cos_theta + hspll->ac_qu * hspll->sin_theta;
    hspll->u_q = -hspll->ac_u * hspll->sin_theta + hspll->ac_qu * hspll->cos_theta;
    
    /* 3. PI控制器 - 将q轴分量控制到0实现锁相 */
    float error = 0.0f - hspll->u_q;
    
    /* 积分项更新(抗饱和处理) */
    hspll->integrator += error * hspll->ki;
    
    /* 计算频率偏差 */
    float freq_deviation = error * hspll->kp + hspll->integrator;
    
    /* 4. 频率更新和限幅 */
    hspll->pll_freq = hspll->nominal_freq + freq_deviation;
    
    if(hspll->pll_freq > SOGI_PLL_FREQ_MAX) {
        hspll->pll_freq = SOGI_PLL_FREQ_MAX;
        hspll->integrator = (SOGI_PLL_FREQ_MAX - hspll->nominal_freq) / hspll->ki;
    } 
    else if(hspll->pll_freq < SOGI_PLL_FREQ_MIN) {
        hspll->pll_freq = SOGI_PLL_FREQ_MIN;
        hspll->integrator = (SOGI_PLL_FREQ_MIN - hspll->nominal_freq) / hspll->ki;
    }
    
    /* 5. 相位更新 */
    hspll->theta += hspll->pll_freq * SOGI_PLL_2PI * hspll->sample_time;
    
    /* 相位限制在0-2π范围内 */
    if(hspll->theta > SOGI_PLL_2PI) {
        hspll->theta -= SOGI_PLL_2PI;
    } 
    else if(hspll->theta < 0.0f) {
        hspll->theta += SOGI_PLL_2PI;
    }
    
    /* 6. 更新三角函数值(使用CMSIS-DSP优化函数) */
    hspll->cos_theta = arm_cos_f32(hspll->theta);
    hspll->sin_theta = arm_sin_f32(hspll->theta);
	
	//更新完成标志位
	if(hspll->u_q<0.15f&&hspll->u_q>-0.15f)
	{
	PLL_flag=1;
	
	}
	else{
		PLL_flag=0;
	}
}

