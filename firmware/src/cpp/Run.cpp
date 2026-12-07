#include "Run.h"
#include <math.h>
extern "C" void InitRDIP(void)
{
    //HAL_Delay(5000);
    //ready = 0;    
    //HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);

    //MotorEncoder::Init();
Logger::Service();
//m_time = 0.0f;
}
extern "C" void RunRDIP(void)   
{
    
    //motor->Service();
    
    //motorEncoder->Service();

    Logger::Service();
    /*
    while(HAL_GPIO_ReadPin(BTN2.port, BTN2.pin) != GPIO_PIN_RESET && !ready){ Logger::Service(); printVal("Press button #2 to start\r\n"); } // Don't start until input is received 
    ready = 1;
    
    rdip->enc1->Service();
    rdip->motor->Service();
    MotorEncoder::Service();
    //rdip->Service();
    //rdip->BalanceSinglePendulum();

    m_time = HAL_GetTick();
    if(m_time % 5 == 0)
    {
    printVal("T:    "); printVal(m_time);
    float motor_cmd = std::sin(m_time * 0.001f) * 360.0f;
    printVal("M:    "); printVal(motor_cmd);
    rdip->motor->SetVel(motor_cmd);
    printVal("V:    "); printVal(MotorEncoder::GetSpeed());
    }
    
    //printVal("works!");
    /*
    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    */
    //HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    
    
    if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
        //HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_3);
        printVal("Button Pressed\r\n");
    }
    else
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
        printVal("Button Released\r\n");
    }    
    HAL_Delay(100);
    
    Logger::Service();
}