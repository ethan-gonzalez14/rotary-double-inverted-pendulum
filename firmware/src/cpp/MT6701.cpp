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
        LOOP_TIME = FOC_LOOP_TIME;
        ALPHA = MOTOR_ALPHA;
        BETA = MOTOR_BETA;
    }
    else if(encID == 1)
    {
        CHIP_SELECT = PENDULUM_ENC1_CS;
        hspi = &hspi1;
        LOOP_TIME = LQR_LOOP_TIME;
        ALPHA = PENDULUM_ALPHA;
        BETA = PENDULUM_BETA;
    }
    else if(encID == 2)
    {
        CHIP_SELECT = PENDULUM_ENC2_CS;
        hspi = &hspi3;
        LOOP_TIME = LQR_LOOP_TIME;
        ALPHA = PENDULUM_ALPHA;
        BETA = PENDULUM_BETA;
    }    
    
    raw_mt6701_angle = 0.0;
    zero_offset = 0.0;
    unwrap_prev_angle = 0.0;

    unwrapped_mt6701_angle = 0.0;
    wrapped_mt6701_angle = 0.0;

    
    //CalculateRawAngle();
    angle_est = 0.0;
    vel_est = 0.0;
}

void MT6701::Service()
{
    CalculateRawAngle();
    CalculateWrappedAngle();
    CalculateUnwrappedAngle();
    CalculateVelocity();
}

void MT6701::CalculateRawAngle()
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
}
void MT6701::CalculateWrappedAngle()
{
    float angle = GetRawAngle();
    angle -= zero_offset;
    wrapped_mt6701_angle = std::fmod(360.0f + (std::fmod(angle, 360.0f)), 360.0f);
}
void MT6701::CalculateUnwrappedAngle()
{
    float angle = GetWrappedAngle();
    unwrap_dtheta = angle - unwrap_prev_angle;
    unwrap_prev_angle = angle;
    if(unwrap_dtheta > 180.0f)
    {
        unwrap_dtheta -= 360.0f;
    }
    else if(unwrap_dtheta < -180.0f)
    {
        unwrap_dtheta += 360.0f;
    }
    unwrapped_mt6701_angle += unwrap_dtheta;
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
void MT6701::SetZeroOffset(float offset)
{
    zero_offset = offset;
}
void MT6701::CalculateVelocity()
{
    
    float error = GetUnwrappedAngle() - (angle_est + vel_est * LOOP_TIME);
    angle_est += vel_est * LOOP_TIME + ALPHA * error;
    vel_est += (BETA / LOOP_TIME) * error;
    mt6701_velocity = vel_est;
}
float MT6701::GetVelocity()
{
    return mt6701_velocity;
}
