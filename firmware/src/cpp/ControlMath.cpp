#include "ControlMath.h"

ControlMath::ControlMath()
{
    DT = (float)CONTROL_SYSTEM_LOOP_TIME / 1000.0f;


    PI_K = 0.0;
    PI_TAU = 0.0;
    PI_INT_LIM = 0.0;

    PI_error = 0.0;
    PI_error_integral = 0.0;

    PI_cmd = 0.0;
}
void ControlMath::Limit(float &val, float min, float max)
{
    if(min <= val)
    {
        if(val <= max)
        {
            return;
        }
        else
        {
            val = max;
            return;
        }
    }
    else
    {
        val = min;
        return;
    }
}
float ControlMath::GetPI(float target, float current)
{
    PI_error = target - current;
    PI_error_integral += PI_error * DT;
    Limit(PI_error_integral, -PI_INT_LIM, PI_INT_LIM);
    PI_cmd = PI_K * ( PI_error + PI_error_integral / PI_TAU);
    return PI_cmd;
}
void ControlMath::SetInitPI(float K, float TAU, float INT_LIM)
{
    PI_K = K;
    PI_TAU = TAU;
    PI_INT_LIM = INT_LIM;
}