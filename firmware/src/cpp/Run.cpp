#include "Run.h"

extern "C" void InitRDIP(void)
{
    enc1 = new Encoder(0);

    motor = new Motor();

    motorEncoder = new MotorEncoder();
}

extern "C" void RunRDIP(void)   
{
    //enc1->Service(); //Update internal values
    
    motor->Service();
    motorEncoder->Service();
    Logger::Service();

    motor->SetVel(360.0);
    //printVal(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1));
    printVal(motorEncoder->GetSpeed());
    /*
    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    */
}