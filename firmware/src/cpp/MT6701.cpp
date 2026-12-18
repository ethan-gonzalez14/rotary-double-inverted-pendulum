#include "MT6701.h"
#include "Logger.h"
#include <cmath>


MT6701::MT6701(int encID)
{
    CHIP_SELECT = {nullptr, 0};
    if(encID == 0)
    {
        CHIP_SELECT = MOTOR_ENC_CS;
        hspi = &hspi2;
    }
    else if(encID == 1)
    {
        CHIP_SELECT = PENDULUM_ENC1_CS;
        hspi = &hspi1;
    }
    else if(encID == 2)
    {
        CHIP_SELECT = PENDULUM_ENC2_CS;
        hspi = &hspi3;
    }    
    
    current_tick = 0;
    last_tick = 0;

    zero_offset = 0.0;
    unwrap_prev_angle = 0.0;

    unwrapped_mt6701_angle = 0.0;
    wrapped_mt6701_angle = 0.0;

    angle_est = CalculateUnwrappedAngle();
    vel_est = 0.0;
}

void MT6701::Service()
{
    current_tick = HAL_GetTick();

    CalculateRawAngle();
    CalculateWrappedAngle();
    CalculateUnwrappedAngle();
    CalculateVelocity();
}

float MT6701::CalculateRawAngle()
{
    //Read the most significant and least significant registers, storing them in index 0 and 1 of 'i2c_data'
    //HAL_I2C_Mem_Read(hi2c, mt6701_ADDRESS, MSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[0], 1, 1);
    //HAL_I2C_Mem_Read(hi2c, MT6701_ADDRESS, LSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[1], 1, 1);

    //raw_mt6701_angle = (360.0 / 16384.0) * ((uint16_t)(i2c_data[0] << 6) | (uint16_t)(i2c_data[1] >> 2));
    //Read SPI and calculate angle
    uint8_t tx[3] = {0, 0, 0};
    uint8_t rx[3] = {0};

    HAL_GPIO_WritePin(CHIP_SELECT.port, CHIP_SELECT.pin, GPIO_PIN_RESET);
    __ASM volatile (".rept 150; nop; .endr;"); //wait at least 100ns
    HAL_SPI_TransmitReceive(
        hspi,
        tx,
        rx,
        3,
        100
    );
    HAL_GPIO_WritePin(CHIP_SELECT.port, CHIP_SELECT.pin, GPIO_PIN_SET);

    uint32_t raw =
                    ((uint32_t)rx[0] << 16) |
                    ((uint32_t)rx[1] << 8) |
                    rx[2];

    uint16_t angle = (raw >> 9) & 0x3FFF;

    raw_mt6701_angle = angle * (360.0f / 16384.0f);

    return raw_mt6701_angle;
}
float MT6701::CalculateWrappedAngle()
{
    float angle = GetRawAngle();
    angle -= zero_offset;
    wrapped_mt6701_angle = std::fmod(360.0 + (std::fmod(angle, 360.0)), 360.0);
    return wrapped_mt6701_angle;
}
float MT6701::CalculateUnwrappedAngle()
{
    float angle = GetWrappedAngle();
    unwrap_dtheta = angle - unwrap_prev_angle;
    unwrap_prev_angle = angle;
    if(unwrap_dtheta > 180.0)
    {
        unwrap_dtheta -= 360.0;
    }
    else if(unwrap_dtheta < -180.0)
    {
        unwrap_dtheta += 360.0;
    }
    unwrapped_mt6701_angle += unwrap_dtheta;
    return unwrapped_mt6701_angle;
}
float MT6701::GetRawAngle()
{
    return raw_mt6701_angle;
}
float MT6701::GetWrappedAngle()
{
    return wrapped_mt6701_angle;
}
float MT6701::GetUnwrappedAngle()
{
    return unwrapped_mt6701_angle;
}
float MT6701::SetZeroOffset(float offset)
{
    zero_offset = offset;
    return zero_offset;
}
float MT6701::CalculateVelocity()
{
    /*  
    for(int i = 0; i < ENC_VEL_SAMPLING_WINDOW_SIZE; i++)
    {
        dthetas[i] = dthetas[i+1];
    }
    float current_angle = GetUnwrappedAngle();
    dthetas[ENC_VEL_SAMPLING_WINDOW_SIZE] = current_angle;
    float dtheta = current_angle - dthetas[0];

    for(int i = 0; i < ENC_VEL_SAMPLING_WINDOW_SIZE; i++)
    {
        dts[i] = dts[i+1];
    }
    float current_time = current_tick;
    dts[ENC_VEL_SAMPLING_WINDOW_SIZE] = current_time;
    float dt = current_time - dts[0];

    if(dt <= 0.0) return 0.0;
    mt6701_velocity = dtheta / (dt / 1000.0);
    */
    
    float error = GetUnwrappedAngle() - (angle_est + vel_est * LOOP_TIME);
    angle_est += vel_est * LOOP_TIME + ALPHA * error;
    vel_est += (BETA / LOOP_TIME) * error;
    mt6701_velocity = vel_est;
    return mt6701_velocity; 
}
float MT6701::GetVelocity()
{
    return mt6701_velocity;
}
