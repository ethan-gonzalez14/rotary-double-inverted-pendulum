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
        static uint32_t current_tick;
        static uint32_t last_tick;

        static volatile uint16_t ticks_period;
        static volatile uint16_t current_input_capture;
        static volatile uint16_t last_input_capture;

        static void CalculateSpeed();

        static volatile float encoder_frequency;

        static float motor_speed;
        
    public:
        static void Init();

        static void Service();
        static void CaptureCallback(TIM_HandleTypeDef *htim);
        
        static float GetSpeed();
};

extern MotorEncoder* motorEncoder;
