#include "Run.h"
#include <cmath>
#include "pwm_output.h"

extern "C" void InitRDIP(void)
{
    HAL_Delay(1000);

    motorEncoder.SetZeroOffset(MOTOR_OFFSET);
    motorEncoder.Service();
    pendulumEncoder1.SetZeroOffset(PENDULUM1_OFFSET);
    pendulumEncoder1.Service();

    pwm_output::Init(&htim1);
    HAL_TIM_Base_Start_IT(&htim1);
    HAL_TIM_Base_Start_IT(&htim6);

    printVal("Initialized");

    Logger::Service();
    HAL_Delay(2000);
}
extern "C" void RunRDIP(void)   
{
    Logger::Service();
    
    if(enable_led)//HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
        can_run = true; 
    }
    else
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
        pwm_output::SetPhaseDutyCycle(0.0f, 0.0f, 0.0f);
        can_run = false;
    }    

    printVal("\nPendulum Angle:         ");
    printVal(pendulum_angle1);
    printVal("\nPendulum Velocity:      ");
    printVal(pendulum_velocity1);
    printVal("\nMotor Angle:         ");
    printVal(motor_angle);
    printVal("\nMotor Velocity:      ");
    printVal(motor_velocity);
    printVal("\nGoal Torque:         ");
    printVal(goal_torque);
    

    // transmit and receive data with the dashboard
    if (Logger::rx_lines.find("SET_LED_ON") != std::string::npos) {enable_led = true; printVal("\nFound!!\n");}
    if (Logger::rx_lines.find("SET_LED_OFF") != std::string::npos) {enable_led = false; printVal("\nNot Found!!!\n");}

    Logger::rx_lines.clear();
    

    HAL_Delay(200);
}
void FOCLoop(void)
{
    motorEncoder.Service();
    
    motor_angle = motorEncoder.GetUnwrappedAngle() * DEG2RAD;
    motor_velocity = motorEncoder.GetVelocity() * DEG2RAD;

    goal_torque = (0.07161972f * motor_angle) + (0.89582747f * pendulum_angle1) + (0.04167855f * motor_velocity) + (0.08459775f * pendulum_velocity1);

    FOC::CalculatePhaseVoltage(goal_torque, motor_angle * RAD2DEG, motor_velocity * RAD2DEG);
    can_run = false;
    if(motorEncoder.GetUnwrappedAngle() < -80.0f || motorEncoder.GetUnwrappedAngle() > 80.0f || can_run == false) //if the motor is outside of bounds, stop it
    {
        pwm_output::SetPhaseDutyCycle(0.0f, 0.0f, 0.0f); // Brake mode if the motor passes bounds
    }
    else if(can_run) //only run the motor if the button is pressed
    {
        FOC::Service();
    }
}
void LQRLoop(void)
{
    pendulumEncoder1.Service();

    pendulum_angle1 = (-1.0) * pendulumEncoder1.GetUnwrappedAngle() * DEG2RAD;
    pendulum_velocity1 = (-1.0) * pendulumEncoder1.GetVelocity() * DEG2RAD;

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