#include "stm32f407_comm_driver.h"
#include "stm32f407_gpio_driver.h"

void USART_init(USART_TypeDef *usart_type, GPIO_TypeDef *port,
    uint8_t pin){

    if((usart_type == USART1) || (usart_type == USART2) || (usart_type == USART3)){
        
        GPIO_init(port,pin,GPIO_PORT_MODE_AF,GPIO_PORT_OUTPUT_TYPE_PP, 
            GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
            GPIO_ALTERNATE_FUNC_AF7);
    }
    else if((usart_type == UART4) || (usart_type == UART5) || (usart_type == USART6)){
        
        GPIO_init(port,pin,GPIO_PORT_MODE_AF,GPIO_PORT_OUTPUT_TYPE_PP, 
            GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
            GPIO_ALTERNATE_FUNC_AF8);
    }


    int usart_mask;

    if((usart_type == USART1) || (usart_type == USART6)){
        if(usart_type == USART1){
            usart_mask = (1u << 4);
        }
        else if(usart_type == USART6){
            usart_mask = (1u << 5);
        }
        RCC -> APB2ENR |= usart_mask;
    }

    else if((usart_type == USART2) || (usart_type == USART3) || (usart_type == UART4) || (usart_type == UART5)){
        if(usart_type == USART2){
            usart_mask = (1u << 17);
        }
        else if(usart_type == USART3){
            usart_mask = (1u << 18);
        }
        else if(usart_type == UART4){
            usart_mask = (1u << 19);
        }
        else if(usart_type == UART5){
            usart_mask = (1u << 20);
        }
        
        RCC -> APB1ENR |= usart_mask;
    }
}


void Send_Byte(char *text, USART_TypeDef *usart_type, 
    GPIO_TypeDef *port, uint8_t pin, float baud_rate, 
    float clock_speed, float oversampling){

    USART_init(usart_type,port,pin);
    float USART_DIV;

    USART_DIV = ((clock_speed / oversampling)/baud_rate);

    uint32_t usart_mantissa = (int) USART_DIV;
    float usart_fraction = USART_DIV - ((float)usart_mantissa);
    usart_fraction = (int)((usart_fraction * oversampling) + 0.5);
    if(usart_fraction == oversampling) {usart_mantissa++; usart_fraction = 0;}
    usart_type ->BRR = ((usart_mantissa << 4) | ((int) usart_fraction << 0));
    // BRR should not be "OR"ed because we do not want previous values from
    // the previous transmission
    
    if(oversampling == 8.0) usart_type -> CR1 |= (1<<15);
    else usart_type ->CR1 &= ~(1u << 15);

    usart_type -> CR1 |= (1 << 3);
    usart_type -> CR1 |= (1 << 13);


    while(*text != '\0'){
        while(!((usart_type ->SR) & (1 << 7))){}
        usart_type -> DR = *text;
        text++;
    }


}

void SPI_init(SPI_TypeDef *SPI_type, uint16_t master_slave, 
    uint16_t data_frame_format,
    uint16_t bit_direction, uint8_t clock_divider, 
    uint8_t clk_polarity,uint8_t clk_phase){
    // SPI (Serial Peripheral Interface): Like UART, it sends data one bit at a time. The main difference
    // is that SPI has a separate-clock wire. STM32 generates the clock, 
    // and the other chip uses it to know when to read each bit. 
    
    // SCK: Serial clock. Sets the timing of the transfer (STM -> device)
    // MOSI: Master Out, Slave In: Carries data sent by STM (STM -> device)
    // MISO: Master In, Slave Out: Carries data returned by the device (device -> STM)
    // CS or NSS: Chip select. Usually pulled low to select the device (STM -> device)

    // SPI loopback:

    // SPI2_SCK = PB13, AF5
    // SPI2_MISO = PB14, AF5
    // SPI2_MOSI = PB15, AF5
    // SPI2_NSS = PB12, AF5

    if(SPI_type == SPI1){
        RCC -> APB2ENR |= (1u << 12);
    }

    else if(SPI_type == SPI2){
        RCC -> APB1ENR |= (1u << 14);
    }

    else if(SPI_type == SPI3){
        RCC -> APB1ENR |= (1u << 15);
    }

    else return;

    uint16_t MASK_frame;

    // master/slave selection
    SPI_type -> CR1 &= ~(1u << 2);
    SPI_type -> CR1 |= (master_slave << 2);
    
    // data frame format selection
    if(data_frame_format == 8) MASK_frame = (0 << 11);
    else if(data_frame_format == 16) MASK_frame = (1 << 11);
    else return;
    SPI_type -> CR1 &= ~(1u << 11);
    SPI_type -> CR1 |= MASK_frame;

    // MSB first / LSB first
    SPI_type -> CR1 &= ~(1u << 7);
    SPI_type -> CR1 |= (bit_direction << 7);

    // software slave management
    // we set the SSM as 1 so that
    // NSS input is controlled by SSI
    // It can stay as master by setting the SSI bit as 1
    // while the pin becomes 0 to select the peripheral
    SPI_type -> CR1 |= (1u << 9);
    SPI_type -> CR1 |= (1u << 8);

    // clock divider
    SPI_type ->CR1 &= ~(0b111u << 3);
    SPI_type ->CR1 |= (clock_divider << 3);

    // clock polarity
    SPI_type -> CR1 &= ~(1u << 1);
    SPI_type -> CR1 |= (clk_polarity << 1);

    // clock phase
    SPI_type -> CR1 &= ~(1u << 0);
    SPI_type -> CR1 |= (clk_phase << 0);

    // peripheral enabled
    SPI_type ->CR1 |= (1u << 6); 

}

void Nokia_5110_Comm(uint8_t pin_no_CS, bool data_command, bool addressing_mode, bool extended_instruction, uint8_t byte,
uint8_t  address_of_x, uint8_t address_of_y, bool reset, int clk, bool chip_enable){

    // x is from 0 to 83
    // y is from 0 to 5

    if(data_command == COMMAND_5110){

    }

    else if(data_command == DATA_5110){


    }

}