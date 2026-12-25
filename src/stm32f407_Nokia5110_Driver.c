#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"
#include "stm32f407_Nokia5110_Driver.h"


void Nokia_5110_LCD_Init(Nokia_5110_Comm_Handle_t handle){

    
        GPIO_init(handle.DC_port, handle.DC_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);

        GPIO_init(handle.reset_port, handle.reset_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);

        GPIO_init(handle.CS_port, handle.CS_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);

        Output_pin_set(handle.CS_port, handle.CS_pin);

        Output_pin_reset(handle.reset_port, handle.reset_pin);
        delay_ms(10);
        Output_pin_set(handle.reset_port, handle.reset_pin);
        delay_ms(10);
        // chose the LCD 
        Output_pin_reset(handle.CS_port, handle.CS_pin);
        // enable the LCD
        Output_pin_reset(handle.DC_port, handle.DC_pin);
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0x21;
        // set the operating voltage to 6V
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0xB1;
        // set the temperature coeeficient
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0x04;
        // optimum bias value is 4 so:
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0x13;
        //  extended instruction set is finished now basic instruction set
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0x20;
        // all pixels are on
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        handle.SPI_type -> DR = 0x09;

        // release the LCD
        while(!((handle.SPI_type-> SR) & (1u << 1))){}
        while((handle.SPI_type-> SR) & (1u << 7)){}

        Output_pin_set(handle.CS_port, handle.CS_pin);

        

    }

    void Nokia_5110_LCD_Send_Message(Nokia_5110_Comm_Handle_t handle){
    }
