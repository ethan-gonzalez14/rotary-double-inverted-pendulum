#pragma once
#include "main.h"
#include "ControlMath.h"
#include "Logger.h"
#include "Encoder.h"
#include "Motor.h"
#include "MotorEncoder.h"

class Control
{
    private:

        ControlMath *piVel;
        ControlMath *piPos;

        uint32_t current_tick;

        uint32_t last_tick;

        float err_int;
    public:
        Control();

        Encoder *enc1;

        Motor *motor;

        void Service();

        void BalanceSinglePendulum();

};