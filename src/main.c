#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"

int main(void){
    
    // SPI2 CLOCK
    GPIO_init(GPIOB, 13, GPIO_PORT_MODE_AF, GPIO_PORT_OUTPUT_TYPE_PP,
    GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
    GPIO_ALTERNATE_FUNC_AF5);
    // SPI2 NSS
    // PB13 setup has already enabled the GPIOB clock, 
    // so you can preload CE high before making PB12 an output.
    Output_pin_set(GPIOB, 12);
    // We set PB12 high before configuring it as an output 
    // so it starts in the deselected state.
    GPIO_init(GPIOB, 12, GPIO_PORT_MODE_OUTPUT, GPIO_PORT_OUTPUT_TYPE_PP,
    GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
    GPIO_ALTERNATE_FUNC_NO);
    // SPI2 MOSI (ONLY MOSI BECAUSE LCD IS CONTROLLED)
    GPIO_init(GPIOB, 15, GPIO_PORT_MODE_AF, GPIO_PORT_OUTPUT_TYPE_PP,
    GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
    GPIO_ALTERNATE_FUNC_AF5);
    // Reset Button
    GPIO_init(GPIOD, 0, GPIO_PORT_MODE_OUTPUT, GPIO_PORT_OUTPUT_TYPE_PP,
    GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
    GPIO_ALTERNATE_FUNC_NO);
    // DC
    GPIO_init(GPIOD, 1, GPIO_PORT_MODE_OUTPUT, GPIO_PORT_OUTPUT_TYPE_PP,
    GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
    GPIO_ALTERNATE_FUNC_NO);   
    // SPI2 INITIALIZATION
    SPI_init(SPI2, SPI_MASTER, 8, MSB, DIVIDER_32, POLARITY_ZERO, PHASE_ZERO);

    // Starting the communication with LCD
    Output_pin_reset(GPIOB, 12); // selecting LCD

    Output_pin_reset(GPIOD, 1); // Sending command to LCD
    return 0;
}