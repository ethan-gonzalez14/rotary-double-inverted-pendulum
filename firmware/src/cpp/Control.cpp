#include "Control.h"
#include <cmath>

Control::Control()
{
    //enc1 = new Encoder(0);

    //motor = new Motor();
    //motor->SetVel(0.0);

    //enc1->SetZeroOffset();
    //motorEncoder = new MotorEncoder();

    piVel = new ControlMath();
    piVel->SetInitPI(4.0, 0.2, 0.0);

    piPos = new ControlMath();
    piPos->SetInitPI(1.0, 0.15, 0.0);

    current_tick = 0;

    last_tick = 0;
    err_int = 0.0f;
}

void Control::Service()
{
    //enc1->Service();
    //motor->Service();
}

void Control::BalanceSinglePendulum()
{
    current_tick = HAL_GetTick();

    if(current_tick - last_tick >= CONTROL_SYSTEM_LOOP_TIME)
    {
        last_tick = current_tick;

    float current_vel = 0.0;//enc1->GetVelocity();
    float current_pos = 0.0;//enc1->GetWrappedAngle();
    
    //printVal("EncVel:   ");
    //printVal(current_vel);
    //printVal("EncPos:   ");
    //printVal(current_pos);
    
    float vel_goal = 0.0;//piPos->GetPI(180.0, current_pos);
    ControlMath::Limit(vel_goal, -270.0, 270.0);
    //printVal("VelGoal:  ");
    //printVal(vel_goal);
    float motor_cmd;
    //if(current_pos < 178.0 || current_pos > 182.0)
    //{
        motor_cmd = piVel->GetPI(vel_goal, current_vel);
    //}
    //else
    //{
    //    motor_cmd = 0.0;
    //}
    float error = 180.0f - current_pos;
    err_int += error;
    ControlMath::Limit(err_int, -360.0, 360.0);
    motor_cmd = 0.0f * (error);
    motor_cmd -= 4.0f * (current_vel);
    motor_cmd += 0.0f * err_int * 0.02;

    ControlMath::Limit(motor_cmd, -360.0, 360.0);
    //printVal("MtrCmd:   ");
    //printVal(motor_cmd);

    
    //motor->SetVel(motor_cmd);
    }
}