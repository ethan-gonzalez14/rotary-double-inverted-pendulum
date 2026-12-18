#pragma once
#include "Constants.h"
#include "main.h"
#include "Logger.h"

using namespace GPIO;

static const float LOOP_TIME = 0.00004f; // 40us = 25kHz loop
static const float ALPHA = 0.006f; 
static const float BETA = 0.000009f; 

extern "C" {
    extern SPI_HandleTypeDef hspi1;
    extern SPI_HandleTypeDef hspi2;
    extern SPI_HandleTypeDef hspi3;
}

class MT6701
{
    private:
        
        uint32_t current_tick;
        uint32_t last_tick;

        GPIOpin CHIP_SELECT;
        SPI_HandleTypeDef *hspi;

        float CalculateRawAngle();
            float raw_mt6701_angle;

        float CalculateWrappedAngle();
            float wrapped_mt6701_angle;
        
        float CalculateUnwrappedAngle();
            float unwrapped_mt6701_angle;
            float unwrap_dtheta;
            float unwrap_prev_angle;

        float CalculateVelocity();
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

        float SetZeroOffset(float offset);

        float GetVelocity();
        float GetWindowVelocity();
    

};