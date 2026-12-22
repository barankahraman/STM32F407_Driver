#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"
#include "stm32f407_Nokia5110_Driver.h"


void Nokia_5110_LCD_Init(SPI_TypeDef *SPI_type, 
    GPIO_TypeDef *MOSI_port, int MOSI_pin, GPIO_TypeDef *MISO_port,
    int MISO_pin, GPIO_TypeDef *CS_port, int CS_pin, 
    GPIO_TypeDef *clock_port, int clock_pin, GPIO_TypeDef *DC_port, int DC_pin){

        uint32_t alternate_function;

        SPI_init(SPI_type, SPI_MASTER, 8, MSB, DIVIDER_16,
        POLARITY_ZERO, PHASE_ZERO);
        
        if((SPI_type == SPI1) || (SPI_type == SPI2)){
            alternate_function = GPIO_ALTERNATE_FUNC_AF5;
        }
        else if (SPI_type == SPI3) alternate_function = GPIO_ALTERNATE_FUNC_AF6;
        else return;

        GPIO_init(MOSI_port, MOSI_pin, GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);

        if(MISO_port){
            GPIO_init(MISO_port, MISO_pin, GPIO_PORT_MODE_AF,
            GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
            GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);
        }

        GPIO_init(CS_port, CS_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);
        
        GPIO_init(clock_port, clock_pin, GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function);

        GPIO_init(DC_port, DC_pin, GPIO_PORT_MODE_OUTPUT,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);
        

    }

    void Nokia_5110_LCD_Send_Message(SPI_TypeDef *SPI_type, uint8_t byte, 
        LCD_send_mode_t data_or_command, GPIO_TypeDef *DC_port, int DC_pin, 
        GPIO_TypeDef *CS_port, int CS_pin){
        
        if(data_or_command == LCD_COMMAND){
            Output_pin_reset(DC_port,DC_pin);
        }
        else if(data_or_command == LCD_DATA){
            Output_pin_set(DC_port, DC_pin);
        }
        else return;

        while((SPI_type -> SR) & (1 << 7)){

        }

        if((SPI_type -> SR) & (1<<1)){
            Output_pin_reset(CS_port,CS_pin);
            SPI_type -> DR = byte;
            while (!((SPI_type -> SR) & (1<<1)))
            {}
            Output_pin_set(CS_port,CS_pin);
        }
    }
