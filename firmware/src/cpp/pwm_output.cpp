#include "pwm_output.h"
#include "Logger.h"
#include <cmath>

TIM_HandleTypeDef* pwm_output::htim = nullptr;

void pwm_output::Init(TIM_HandleTypeDef* timer)
{
    if (timer == nullptr) {printVal("PWM Timer not initialized!"); return;}
    htim = timer;

    htim->Instance->CCR1 = 0;
    htim->Instance->CCR2 = 0;
    htim->Instance->CCR3 = 0;

    printVal(HAL_TIM_PWM_Start(htim, TIM_CHANNEL_1));
    printVal(HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_1));
    //printVal(HAL_TIM_PWM_Start(htim, TIM_CHANNEL_2));
    //printVal(HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_2));
    //printVal(HAL_TIM_PWM_Start(htim, TIM_CHANNEL_3));
    //printVal(HAL_TIMEx_PWMN_Start(htim, TIM_CHANNEL_3));
}

void pwm_output::SetDutyCycle(uint8_t channel, float duty_cycle)
{
    if (htim == nullptr) return;
    if (!std::isfinite(duty_cycle)) return;

    if (duty_cycle < 0.0f) duty_cycle = 0.0f;
    if (duty_cycle > MAX_SAFE_DUTY_CYCLE) duty_cycle = MAX_SAFE_DUTY_CYCLE;

    uint32_t pulse_ccr = static_cast<uint32_t>(htim->Instance->ARR * duty_cycle); // center-aligned: CCR = ARR * D

    switch(channel)
    {
        case 1:
            htim->Instance->CCR1 = pulse_ccr;
            break;
        case 2:
            //htim->Instance->CCR2 = pulse_ccr;
            break;
        case 3:
            //htim->Instance->CCR3 = pulse_ccr;
            break;
        default:
            printVal("Invalid PWM channel number!");
            break;
    }

}

void pwm_output::SetPhaseDutyCycle(float duty_cycle_U, float duty_cycle_V, float duty_cycle_W)
{
    if (!std::isfinite(duty_cycle_U) || !std::isfinite(duty_cycle_V) || !std::isfinite(duty_cycle_W)) return;

    SetDutyCycle(1, duty_cycle_U);
    SetDutyCycle(2, duty_cycle_V);
    SetDutyCycle(3, duty_cycle_W);
}

void pwm_output::Disable()
{
    if (htim == nullptr) return;

    htim->Instance->BDTR &= ~TIM_BDTR_MOE; // disable all PWM outputs
}

pwm_output::pwm_output()
{
    // Constructor
}
