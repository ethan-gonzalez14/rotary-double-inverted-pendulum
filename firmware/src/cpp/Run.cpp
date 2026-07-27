#include "Run.h"

extern "C" void InitRDIP(void)
{
    rdip = new Control();

    ready = 0;
}

extern "C" void RunRDIP(void)   
{
    rdip->Service();
    //motor->Service();
    //encoder->Service();
    //motorEncoder->Service();
    Logger::Service();

    while(HAL_GPIO_ReadPin(BTN2.port, BTN2.pin) != GPIO_PIN_RESET && !ready){ Logger::Service(); printVal("Press button #2 to start\r\n"); } // Don't start until input is received 
    ready = 1;
    


    

    
    rdip->BalanceSinglePendulum();

    if(HAL_GPIO_ReadPin(BTN1.port, BTN1.pin) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
    }
    else if (HAL_GPIO_ReadPin(BTN2.port, BTN2.pin) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
    }
    
    //printVal("works!");
    /*
    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    */
}