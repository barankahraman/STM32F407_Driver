#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"

int main(void){
    
    SPI_init(SPI2, GPIOB, 12, SPI_MASTER, 8, MSB,
    DIVIDER_32);

    SPI_init(SPI2, GPIOB, 12, SPI_MASTER, 8, MSB,
    DIVIDER_32);

    // first configure the SPI then configure the pins 
    // so that there wont be same initializations

    return 0;
}