#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"
#include "stm32f407_Nokia5110_Driver.h"
#include <stdio.h>

int main(void){

    /*
    Nokia_5110_LCD_Init(SPI1, GPIOA, 7, 
        NULL, NULL, GPIOA, 4, GPIOA, 5, GPIOB, 2);

    GPIO_init(GPIOB, 1, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP,
        GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO,
        GPIO_ALTERNATE_FUNC_NO);
    
    Output_pin_set(GPIOA, 4);

    Output_pin_reset(GPIOB, 1);
    delay_ms(10);

    Output_pin_set(GPIOB, 1);
    delay_ms(10);

    Nokia_5110_LCD_Send_Message(SPI1, 10101010, 
        LCD_DATA, GPIOB, 2, GPIOA, 4);

    */
    
        GPIO_init(GPIOD, 12, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP,
        GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO,
        GPIO_ALTERNATE_FUNC_NO);

        Systick_init();

        while(1){
            Output_pin_set(GPIOD,12);
            delay_ms(10);

            Output_pin_reset(GPIOD, 12);
            delay_ms(10);
        }

}

