#pragma once
#include "Constants.h"
#include "main.h"
#include "Logger.h"

using namespace GPIO;
//Constants for the Alpha-Beta velocity filter --- rough estimates base on bandwith
static const float FOC_LOOP_TIME = 0.00004f; // 40us = 25kHz loop
static const float MOTOR_ALPHA = 0.0248f; 
static const float MOTOR_BETA = 0.000156f;
// static const float LQR_LOOP_TIME = 0.001f; // 1ms = 1kHz loop
// static const float PENDULUM_ALPHA = 0.31408f;
// static const float PENDULUM_BETA = 0.029514f;
static const float LQR_LOOP_TIME  = 0.001f;      // 1ms = 1kHz loop
static const float PENDULUM_ALPHA = 0.11625f;    // ~10 Hz critically damped (r = 0.94008)
static const float PENDULUM_BETA  = 0.00359f;

extern "C" {
    extern SPI_HandleTypeDef hspi1;
    extern SPI_HandleTypeDef hspi2;
    extern SPI_HandleTypeDef hspi3;
}

class MT6701
{
    private:
        
        float LOOP_TIME;
        float ALPHA;
        float BETA;

        GPIOpin CHIP_SELECT;
        SPI_HandleTypeDef *hspi;

        void CalculateRawAngle();
            float raw_mt6701_angle;

        void CalculateWrappedAngle();
            float wrapped_mt6701_angle;
        
        void CalculateUnwrappedAngle();
            float unwrapped_mt6701_angle;
            float unwrap_dtheta;
            float unwrap_prev_angle;

        void CalculateVelocity();
            float mt6701_velocity;
            //float dthetas[ENC_VEL_SAMPLING_WINDOW_SIZE + 1] = {};
            //float dts[ENC_VEL_SAMPLING_WINDOW_SIZE + 1] = {};
            float angle_est;
            float vel_est;
            
            

        float zero_offset;
    public:
        MT6701(int encID);

        void Service();

        float GetRawAngle();
        float GetWrappedAngle();
        float GetUnwrappedAngle();

        void SetZeroOffset(float offset);

        float GetVelocity();
        float GetWindowVelocity();
    

};