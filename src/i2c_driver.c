#include "i2c_driver.h"
/*The peripheral input clock must be programmed in the I2C_CR2 register to generate correcttimings.
 The peripheral input clock frequency must be at least:• 2 MHz in Sm mode• 4 MHz in Fm mode*/
void I2C_confriguration()
{

    RCC->AHB1ENR |= RCC_APB1ENR_I2C1EN;
    RCC->APB1ENR |= RCC_AHB1ENR_GPIOBEN;
    I2C1->CR1 |= (1 << 0); // Enabling i2c peripheral

    GPIOB->MODER |= (2 << 16) | (2 << 18);                 // Selecting alternate funtion mode
    GPIOB->OTYPER |= (GPIO_OTYPER_OT8 | GPIO_OTYPER_OT9); // Selecting open-drain confriguration for pin PB8 and PB9

    GPIOB->OSPEEDR = (3 << 16 | 3 << 18); // High speed mode for pin PB8 and PB9

    GPIOB->PUPDR |= (1 << 16 | 1 << 18); // PULL UP CONFRIGURAION for pin PB8 and PB9

    GPIOB->AFR[1] |= (4 << 4) | (4 << 0); // i2c mapped to afrh register

    I2C1->CR1 |= (1 << 15); // Reset
    I2C1->CR1 &= ~(1 << 15);
}
void I2c_peri_Clock_control()
{

    I2C1->CR2 |= (16 << 0); // PCLK frequency in MHz

    // CONFIGURE the clock control register
    I2C1->CCR |= (80 << 0);

    // Rise time register
    I2C1->TRISE |= (17 << 0);

    
}

void I2C_Start()
{
    I2C1->CR1|=I2C_CR1_ACK;
    I2C1->CR1|=I2C_CR1_START;
    while (!(I2C1->SR1 & 1 << 0))
        ;
}

void I2C_Write(uint8_t data)
{

    while (!(I2C1->SR1 & 1 << 7))
        ; // This indicates that Data register is empty (transmitters)

    I2C1->DR = data;

    while (!(I2C1->SR1 & 1 << 2))
        ; // this indicates the bit of last data transmission
}

void I2C_Address(uint8_t address)
{

    I2C1->DR = address;

    while (!(I2C1->SR1 & 1 << 1))
        ;

    uint8_t temp = (I2C1->SR1 | I2C1->SR2); // CLEAR THE ADDR BIT BY READING SR1 AND SR2 REGISTER
}

void write_multi(uint8_t *data ,uint8_t size){
    while(size){
        while(!(I2C1->SR1 & 1<<7));
        I2C1->DR=*data++;
        size--;
        while(!(I2C1->SR1 & 1<<2));

    }
}
void I2C_Stop()
{
    I2C1->CR1 |= I2C_CR1_STOP;
}

void I2C_Read(uint8_t address , uint8_t *buffer , uint8_t size){
    // if only one byte is needed to be read
    /*the Acknowledge disable is made during EV6 (before the ADDR flag is cleared) and the STOP condition generation is made after EV6.*/
    //send address
    //wait for ADDR bit to set 
    //CLEAR THE ACK bit
    //wait RxNE bit to set 
    //Read the data form the DR

    uint8_t remaining = size;

    if (size ==1 ){

        I2C1->DR|=address;

        while(!(I2C1->SR1 & 1<<1));

        I2C1->CR1&=~(1<<10); //CLEAR THE ack BIT

        uint8_t temp = (I2C1->SR1 | I2C1->SR2); // CLEARING THE ADDR BIT

        I2C1->CR1|=(1<<9); //STOP CONDITION 

        while(!(I2C1->SR1 & 1<<6)); // wait for RxNE bit to set 


        buffer[size - remaining]=I2C1->DR; 


        
    }

    else{
          I2C1->DR|=address;

        while(!(I2C1->SR1 & 1<<1));

        I2C1->CR1&=~(1<<10); //CLEAR THE ack BIT

        uint8_t temp = (I2C1->SR1 | I2C1->SR2); // CLEARING THE ADDR BIT

        while( remaining >2 ){

            while(!(I2C1->SR1 & 1<<6));
            buffer[size - remaining]= I2C1->DR;

            I2C1->CR1|=(1<<10); //set the ACK bit

            remaining--;
        }

        //reading the second last byte
        while(!(I2C1->SR1 & 1<<6));
        buffer[size -remaining]= I2C1->DR;
        I2C1->CR1 &=~(1<<10); //clearing the ACK bit to signal end of the transmission 
        I2C1->CR1|=(1<<9); //STOP CONDITION 
        remaining --;

        //reading the last byte
        while(!(I2C1->SR1 & 1<<6));
        buffer[size -remaining]= I2C1->DR;
       

    
    }
}