#include "ControlMath.h"

ControlMath::ControlMath()
{
    PI_K = 0.0;
    PI_TAU = 0.0;
    DT = (float)CONTROL_SYSTEM_LOOP_TIME / 1000.0;

    PI_error = 0.0;
    PI_error_integral = 0.0;

    PI_cmd = 0.0;
}
float ControlMath::GetPI(float target, float current)
{
    PI_error = target - current;
    PI_error_integral += PI_error * DT;
    PI_cmd = PI_K * ( PI_error + PI_error_integral / PI_TAU);
    return PI_cmd;
}
void ControlMath::SetInitPI(float K, float TAU)
{
    PI_K = K;
    PI_TAU = TAU;
}