#include "stm32f407xx.h"


typedef enum{
    LCD_COMMAND,
    LCD_DATA
}LCD_send_mode_t;

void Nokia_5110_LCD_Init(SPI_TypeDef *SPI_type, 
    GPIO_TypeDef *MOSI_port, int MOSI_pin, GPIO_TypeDef *MISO_port,
    int MISO_pin, GPIO_TypeDef *CS_port, int CS_pin, 
    GPIO_TypeDef *clock_port, int clock_pin, GPIO_TypeDef *DC_port, int DC_pin);

void Nokia_5110_LCD_Send_Message(SPI_TypeDef *SPI_type, uint8_t byte, 
    LCD_send_mode_t data_or_command, GPIO_TypeDef *DC_port, int DC_pin,
    GPIO_TypeDef *CS_port, int CS_pin);

