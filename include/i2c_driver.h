#include<stm32f446xx.h>
/*The peripheral input clock must be programmed in the I2C_CR2 register to generate correcttimings.
 The peripheral input clock frequency must be at least:• 2 MHz in Sm mode• 4 MHz in Fm mode*/
void I2c_peri_Clock_control();
void I2C_confriguration();
void I2C_Start();
void I2C_Write(uint8_t data);
void I2C_Address(uint8_t address);
void write_multi(uint8_t *data ,uint8_t size);
void I2C_Stop();
void I2C_Read(uint8_t address , uint8_t *buffer , uint8_t size);
