#include"i2c_driver.h"
#define MPU_ADD 0xD0
#define PWR_MGMT_1   0x6B
#define SMPLRT_DIV   0x19
#define CONFIG       0x1A
#define GYRO_CONFIG  0x1B
#define INT_ENABLE   0x38
#define ACCEL_XOUT_H 0x3B
#define ACCEL_YOUT_H 0x3D
#define ACCEL_ZOUT_H 0x3F
#define GYRO_XOUT_H  0x43
#define GYRO_YOUT_H  0x45
#define GYRO_ZOUT_H  0x47

uint16_t Accel_X_RAW = 0;
uint16_t Accel_Y_RAW = 0;
uint16_t Accel_Z_RAW = 0;

float ax,ay,az;

uint8_t check;

void MPU_write(uint8_t Address, uint8_t Reg, uint8_t Data){
    I2C_Start();
    I2C_Address(Address);
    I2C_Write(Reg);
    I2C_Stop();
}
void MPU_read(uint8_t Address , uint8_t Reg, uint8_t *buffer,uint8_t size)
{
   I2C_Start();
   I2C_Address(Address);
   I2C_Write(Reg);
   I2C_Start();
   
   

}
int main()
{

    while(1)
    {

    }

}