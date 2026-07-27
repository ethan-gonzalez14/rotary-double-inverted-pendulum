#include "Motor.h"
#include <cmath>

Motor::Motor()
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

    current_tick = 0.0;
    last_tick = 0.0;

    pulse_value = 0.0;
    motor_dir = 0;

    TIM2 -> CCR1 = pulse_value; // initial speed = 0

}

void Motor::Service()
{
    current_tick = HAL_GetTick();

    if(current_tick - last_tick >= MOTOR_LOOP_TIME)
    {
        last_tick = current_tick;
        TIM2 -> CCR1 = pulse_value;
        if(motor_dir)
        {
            HAL_GPIO_WritePin(DIR_MOTOR.port, DIR_MOTOR.pin, GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(DIR_MOTOR.port, DIR_MOTOR.pin, GPIO_PIN_RESET);
        }
    }
}

void Motor::SetVel(float vel)
{

    if(vel < 0)
    {
        motor_dir = 0;
    }
    else
    {
        motor_dir = 1;
    }
    vel /= 360.0; //convert from degrees/sec
    vel = std::fabs(vel);
    pulse_value = vel * (MOTOR_PWM_ARR + 1);

}

void Motor::Stop()
{

}