#pragma once

#include "Constants.h"
#include "main.h"
#include "Logger.h"

extern "C" {
    extern TIM_HandleTypeDef htim3;
}

class MotorEncoder
{
    private:
        uint32_t current_tick;
        uint32_t last_tick;

        uint16_t ticks_period;
        uint16_t last_input_capture;

        void CalculateSpeed();

        float encoder_frequency;

        float motor_speed;
        
    public:
        MotorEncoder();
        
        void Service();
        void CaptureCallback(TIM_HandleTypeDef *htim);
        
        float GetSpeed();
};

extern MotorEncoder* motorEncoder;
