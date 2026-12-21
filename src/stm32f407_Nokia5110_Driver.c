#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"



void Nokia_5110_LCD_Init(SPI_TypeDef *SPI_type, 
    GPIO_TypeDef *MOSI_port, int MOSI_pin, GPIO_TypeDef *MISO_port,
    int MISO_pin, GPIO_TypeDef *CS_port, int CS_pin, 
    GPIO_TypeDef *clock_port, int clock_pin, GPIO_TypeDef *DC_port, int DC_pin){

        uint32_t alternate_function;

        SPI_init(SPI_type, SPI_MASTER, 8, MSB, DIVIDER_16,
        POLARITY_ZERO, PHASE_ZERO);
        
        if(SPI_type != SPI3){
            alternate_function = GPIO_ALTERNATE_FUNC_AF5;
        }
        else alternate_function = GPIO_ALTERNATE_FUNC_AF6;

        GPIO_init(MOSI_port, MOSI_pin, GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);

        if(MISO_port){
            GPIO_init(MISO_port, MISO_pin, GPIO_PORT_MODE_AF,
            GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
            GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);
        }

        GPIO_init(CS_port, CS_pin, GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);
        
        GPIO_init(clock_port, clock_pin, GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);

        GPIO_init(DC_port, DC_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);
        

    }

    void Nokia_5110_LCD_Send_Message(SPI_TypeDef *SPI_type, uint8_t byte){
        while((SPI_type -> SR) & (1 << 7)){

        }
        
        if((SPI_type -> SR) & (1<<1)){
            SPI_type -> DR = byte;
        }
    }
