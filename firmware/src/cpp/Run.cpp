#include "Run.h"
#include <cmath>
#include "pwm_output.h"

extern "C" void InitRDIP(void)
{
    HAL_Delay(5000);

    pwm_output::Init(&htim1);
    HAL_TIM_Base_Start_IT(&htim1);
    HAL_TIM_Base_Start_IT(&htim6);
    //ready = 0;    
    //HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);

    motorEncoder.SetZeroOffset(MOTOR_OFFSET);
    motorEncoder.Service();
    
    pendulumEncoder1.Service();
}
extern "C" void RunRDIP(void)   
{
    Logger::Service();
    
    if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
        //HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_3);
        //printVal("Button Pressed & PWM\r\n");
        //pwm_output::SetDutyCycle(3, 0.25f);
    
       //pwm_output::SetPhaseDutyCycle(0.3f, 0.0f, 0.0f);
       run = true; 
    }
    else
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
        pwm_output::SetPhaseDutyCycle(0.0f, 0.0f, 0.0f);
        //printVal("Button Released\r\n");
        run = false;
    }    

    
    /*
    printVal("\r\nWrapped Angle:    ");
    printVal(motorEncoder.GetRawAngle());
    printVal("\r\nUnwrapped Angle:  ");
    printVal(motorEncoder.GetUnwrappedAngle());
    printVal("\r\nVelocity:         ");
    printVal(motorEncoder.GetVelocity());
    */

    printVal("\r\nAngle:         ");
    printVal(mt6701_angle);

    
    HAL_Delay(100);
}
void FOCLoop(void)
{
    //pwm_output::SetPhaseDutyCycle(0.3f, 0.0f, 0.0f);
    motorEncoder.Service();
    mt6701_velocity = motorEncoder.GetVelocity();
    mt6701_angle = motorEncoder.GetWrappedAngle();

    FOC::CalculatePhaseVoltage(0.05f, mt6701_angle, mt6701_velocity);
    if(!run)
    {
        return;
    }
    FOC::Service();
}
void LQRLoop(void)
{
    
}

extern "C" void HAL_TIM_PeriodElapsedCallback(
    TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        FOCLoop();
    }

    else if (htim->Instance == TIM6)
    {
        LQRLoop();
    }
}