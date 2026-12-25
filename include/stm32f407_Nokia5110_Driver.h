#include "stm32f407xx.h"

typedef struct{
    SPI_TypeDef     *SPI_type;
    bool            data_or_command;
    bool            vertical_horizontal_addressing;
    bool            extenden_instruction;
    uint16_t        byte_to_send;
    uint8_t         address_of_x;
    uint8_t         address_of_y;
    GPIO_TypeDef    *reset_port;
    uint32_t        reset_pin;
    GPIO_TypeDef    *DC_port;
    uint32_t        DC_pin;
    GPIO_TypeDef    *CS_port;
    uint8_t         CS_pin;
    
} Nokia_5110_Comm_Handle_t;


void Nokia_5110_LCD_Init(Nokia_5110_Comm_Handle_t handle);

void Nokia_5110_LCD_Send_Message(Nokia_5110_Comm_Handle_t handle);

