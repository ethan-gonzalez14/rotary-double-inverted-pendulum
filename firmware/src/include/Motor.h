#pragma once
#include "main.h"
#include "Constants.h"
#include "Logger.h"
using namespace GPIO;

extern "C" {
    extern TIM_HandleTypeDef htim2;
}

class Motor
{
    private:
        uint32_t pulse_value;
        bool motor_dir;

        uint32_t current_tick;
        uint32_t last_tick;

    public:
        Motor();

        void Service();
        void SetVel(float vel);
        void Stop();
};