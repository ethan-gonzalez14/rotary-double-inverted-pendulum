#include "Run.h"
#include <cmath>
#include <algorithm>
#include "pwm_output.h"

extern "C" void InitRDIP(void)
{
    HAL_Delay(1000);

    motorEncoder.SetZeroOffset(MOTOR_OFFSET);
    motorEncoder.Service();
    pendulumEncoder1.SetZeroOffset(PENDULUM1_OFFSET);
    pendulumEncoder1.Service();
    pendulumEncoder2.SetZeroOffset(PENDULUM2_OFFSET);
    pendulumEncoder2.Service();

    pwm_output::Init(&htim1);
    HAL_TIM_Base_Start_IT(&htim1);
    HAL_TIM_Base_Start_IT(&htim6);

    printVal("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nInitialized\n");

    Logger::Service();
    HAL_Delay(2000);
}
extern "C" void RunRDIP(void)   
{
    Logger::Service();
        
    // transmit and receive data with the dashboard
    if (Logger::rx_lines.find("SET_LED_ON") != std::string::npos) {enable_led = true; can_run = true;}
    if (Logger::rx_lines.find("SET_LED_OFF") != std::string::npos) {enable_led = false; can_run = false;}

    Logger::rx_lines.clear();

    printVal("\nPendulum 1 Angle:         ");
    printVal(pendulum_angle1 * RAD2DEG);
    printVal("\nPendulum 1 Velocity:      ");
    printVal(pendulum_velocity1 * RAD2DEG);
    printVal("\nPendulum 2 Angle:         ");
    printVal(pendulum_angle2 * RAD2DEG);
    printVal("\nPendulum 2 Velocity:      ");
    printVal(pendulum_velocity2 * RAD2DEG);
    printVal("\nMotor Angle:              ");
    printVal(motor_angle * RAD2DEG);
    printVal("\nMotor Velocity:           ");
    printVal(motor_velocity * RAD2DEG);
    printVal("\nCommanded Torque:         ");
    printVal(goal_torque);
    
    if(enable_led) HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
    else HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);

    HAL_Delay(200);
}
void FOCLoop(void)
{
    motorEncoder.Service();
    
    motor_angle = motorEncoder.GetUnwrappedAngle() * DEG2RAD;
    motor_velocity = motorEncoder.GetVelocity() * DEG2RAD;
    
    
    //goal_torque = (0.05413942f * motor_angle) + (0.83367477f * pendulum_angle1) + (0.04069083f * motor_velocity) + (0.08122234f * pendulum_velocity1);
    goal_torque = (-0.01653987f * motor_angle) + (-1.04864097f * pendulum_angle1) + (-4.36726521f * pendulum_angle2) + (-0.03929778f * motor_velocity) + (-0.4522498f * pendulum_velocity1) + (-0.56301116f * pendulum_velocity2);

    goal_torque = std::clamp(goal_torque, -0.5f, 0.5f);

    FOC::CalculatePhaseVoltage(goal_torque, motor_angle * RAD2DEG, motor_velocity * RAD2DEG);

    if(motorEncoder.GetUnwrappedAngle() < -80.0f || motorEncoder.GetUnwrappedAngle() > 80.0f || can_run == false) //if the motor is outside of bounds, stop it
    {
        pwm_output::SetPhaseDutyCycle(0.0f, 0.0f, 0.0f); // Brake mode if the motor passes bounds
    }
    else if(can_run) //only run if enabled
    {
        FOC::Service();
    }
}
void LQRLoop(void)
{
    pendulumEncoder1.Service();
    pendulumEncoder2.Service();

    pendulum_angle1 = (-1.0f) * pendulumEncoder1.GetUnwrappedAngle() * DEG2RAD;
    pendulum_velocity1 = (-1.0f) * pendulumEncoder1.GetVelocity() * DEG2RAD;

    pendulum_angle2 = (-1.0f) * pendulumEncoder2.GetUnwrappedAngle() * DEG2RAD;
    pendulum_velocity2 = (-1.0f) * pendulumEncoder2.GetVelocity() * DEG2RAD;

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