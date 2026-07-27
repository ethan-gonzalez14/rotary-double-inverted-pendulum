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
        Encoder *enc1;

        Motor *motor;

        ControlMath *piVel;
        ControlMath *piPos;

        uint32_t current_tick;

        uint32_t last_tick;
    public:
        Control();
        void Service();
        
        void BalanceSinglePendulum();

};