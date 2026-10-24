#pragma once

#include "Constants.h"
#include "main.h"
//#include "Logger.h"

const float MAX_SAFE_DUTY_CYCLE = 0.9f;
//uint32_t PWM_FREQ = CLOCK_FREQ / (TIM1_ARR + 1);

class pwm_output
{
    private:

        static TIM_HandleTypeDef* htim;

    public:

        pwm_output();

        static void Init(TIM_HandleTypeDef* timer);

        static void SetDutyCycle(uint8_t channel, float duty_cycle);
        
        static void SetPhaseDutyCycle(float duty_cycle_U, float duty_cycle_V, float duty_cycle_W);
        
        static void Disable();
};  