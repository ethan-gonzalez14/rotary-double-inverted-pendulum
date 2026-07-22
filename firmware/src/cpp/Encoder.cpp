#include "Encoder.h"

static const uint8_t MT6701_ADDRESS = 0x06;

Encoder::Encoder(int i2cEncoderChannel)
{
    if(i2cEncoderChannel == 1)
    {
        enc_sda_pin = SDA_ENC2;
        enc_scl_pin = SCL_ENC2;
        hi2c = &hi2c2;
    }
    else
    {
        enc_sda_pin = SDA_ENC1;
        enc_scl_pin = SCL_ENC1;
        hi2c = &hi2c1; 
    }

    zero_offset = 0.0;
}

double Encoder::GetAngle()
{
    //Read the most significant and least significant registers, storing them in index 0 and 1 of 'i2c_data'
    HAL_I2C_Mem_Read(hi2c, ENCODER_ADDRESS, MSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[0], 1, HAL_MAX_DELAY);
    HAL_I2C_Mem_Read(hi2c, ENCODER_ADDRESS, LSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[1], 1, HAL_MAX_DELAY);

    //printVal(status == HAL_OK ? "OK\r\n" : "FAIL\r\n");
    /*
    printVal("0: ");
    printVal((double)i2c_data[0]);
    printVal("\r\n1: ");
    printVal((double)i2c_data[1]);
    */
    encoder_angle = (360.0 / 16384.0) * ((uint16_t)(i2c_data[0] << 6) | (uint16_t)(i2c_data[1] >> 2));
    encoder_angle -= zero_offset;
    return encoder_angle;
}

double Encoder::SetZeroOffset()
{
    zero_offset = GetAngle();
    return zero_offset;
}