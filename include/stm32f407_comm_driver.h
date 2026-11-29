#include "stm32f407xx.h"


#define SPI_MASTER      1u
#define SPI_SLAVE       0u

#define MSB             0u
#define LSB             1u

void USART_init(USART_TypeDef *usart_type, GPIO_TypeDef *port,
    uint8_t pin);


void Send_Byte(char *text, USART_TypeDef *usart_type, 
    GPIO_TypeDef *port, uint8_t pin, float baud_rate, float clock_speed,
    float oversampling);

void SPI_init(SPI_TypeDef *SPI_type,GPIO_TypeDef *port, 
    uint8_t pin, uint16_t master_slave, uint16_t data_frame_format,
    uint16_t bit_direction);