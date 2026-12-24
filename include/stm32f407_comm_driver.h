#include "stm32f407xx.h"
#include <stdbool.h>

#define SPI_MASTER      1u
#define SPI_SLAVE       0u

#define MSB             0u
#define LSB             1u

#define DIVIDER_2       0b000u
#define DIVIDER_4       0b001u
#define DIVIDER_8       0b010u
#define DIVIDER_16      0b011u
#define DIVIDER_32      0b100u
#define DIVIDER_64      0b101u
#define DIVIDER_128     0b110u
#define DIVIDER_256     0b111u

#define POLARITY_ZERO   0B0U
#define POLARITY_ONE    0B1U

#define PHASE_ZERO      0B0U
#define PHASE_ONE       0B1U
#define DATA_5110       1U
#define COMMAND_5110    0U


typedef struct{
    USART_TypeDef   *usart_type;
    GPIO_TypeDef    *port;
    uint8_t         pin;
    float           baud_rate;
    float           clock_speed;
    float           oversampling;
    char            *text;
} Usart_Handle_t;

void USART_init(Usart_Handle_t handle);

void Send_Byte_Usart(Usart_Handle_t handle);

typedef struct{
    SPI_TypeDef     *SPI_type;
    uint16_t        master_slave;
    uint16_t        data_frame_format;
    uint16_t        bit_direction;
    uint8_t         clock_divider;
    uint8_t         clk_polarity;
    uint8_t         clk_phase;
} SPI_Handle_t;

void SPI_init(SPI_Handle_t handle);

void Nokia_5110_Comm(uint8_t pin_no_CS, bool data_command, 
    bool addressing_mode, bool extended_instruction, uint8_t byte,
    uint8_t  address_of_x, uint8_t address_of_y, bool reset, int clk, 
    bool chip_enable);

// PD is always 0 (which means chip is active)