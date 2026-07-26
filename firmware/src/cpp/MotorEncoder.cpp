#include "MotorEncoder.h"

MotorEncoder* motorEncoder = nullptr;
MotorEncoder::MotorEncoder()
{
    HAL_TIM_IC_Start_IT(&htim3, TIM_CHANNEL_4);

    current_tick = 0;
    last_tick = 0;

    ticks_period = 0;
    last_input_capture = 0;

    encoder_frequency = 0.0f;
    motor_speed = 0.0f;
}

void MotorEncoder::Service()
{
    current_tick = HAL_GetTick();

    if(current_tick - last_tick >= MOTOR_ENCODER_LOOP_TIME)
    {
        last_tick = current_tick;

        CalculateSpeed();
    }
}

extern "C" void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    motorEncoder->CaptureCallback(htim);
}

void MotorEncoder::CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3) 
    {
        if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4) 
        {
            uint16_t current_input_capture = (uint16_t) HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
            
            ticks_period = current_input_capture - last_input_capture;
            last_input_capture = current_input_capture;
            
            if(ticks_period == 0) return;
            encoder_frequency = (CLOCK_FREQUENCY / 144.0) / (float)ticks_period;
        }
    }
}

void MotorEncoder::CalculateSpeed()
{
    if(encoder_frequency <= 0) return;
    motor_speed = encoder_frequency / (600.0 / 360.0); //At max speed, the freq = 600hz and speed = 360deg/s
}

float MotorEncoder::GetSpeed()
{
    return motor_speed;
}
