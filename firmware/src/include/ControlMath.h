#pragma once
#include "Constants.h"
class ControlMath
{
    private:

            float DT; //takes the value from Constants.h in miliseconds and converts to seconds 

        void Service();

        //PI Control

            float PI_K;
            float PI_TAU;

            float PI_error;
            float PI_error_integral;
            float PI_INT_LIM;

            float PI_cmd;

    public:
        ControlMath();

        static void Limit(float &val, float min, float max);

        float GetPI(float target, float current);
        void SetInitPI(float K, float TAU, float INT_LIM);



};