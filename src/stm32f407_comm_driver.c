#include "stm32f407_comm_driver.h"
#include "stm32f407_gpio_driver.h"
#include <stdio.h>

void USART_init(Usart_Handle_t handle){

    if((handle.usart_type == USART1) || (handle.usart_type == USART2) || 
    (handle.usart_type == USART3)){
        
        GPIO_init(handle.port,handle.pin,GPIO_PORT_MODE_AF,GPIO_PORT_OUTPUT_TYPE_PP, 
            GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
            GPIO_ALTERNATE_FUNC_AF7);
    }
    else if((handle.usart_type == UART4) || (handle.usart_type == UART5) || 
    (handle.usart_type == USART6)){
        
        GPIO_init(handle.port,handle.pin,GPIO_PORT_MODE_AF,GPIO_PORT_OUTPUT_TYPE_PP, 
            GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO,
            GPIO_ALTERNATE_FUNC_AF8);
    }


    int usart_mask;

    if((handle.usart_type == USART1) || (handle.usart_type == USART6)){
        if(handle.usart_type == USART1){
            usart_mask = (1u << 4);
        }
        else if(handle.usart_type == USART6){
            usart_mask = (1u << 5);
        }
        RCC -> APB2ENR |= usart_mask;
    }

    else if((handle.usart_type == USART2) || (handle.usart_type == USART3) || 
    (handle.usart_type == UART4) || (handle.usart_type == UART5)){
        if(handle.usart_type == USART2){
            usart_mask = (1u << 17);
        }
        else if(handle.usart_type == USART3){
            usart_mask = (1u << 18);
        }
        else if(handle.usart_type == UART4){
            usart_mask = (1u << 19);
        }
        else if(handle.usart_type == UART5){
            usart_mask = (1u << 20);
        }
        
        RCC -> APB1ENR |= usart_mask;
    }
}


void Send_Byte_Usart(Usart_Handle_t handle){

    USART_init(handle);
    float USART_DIV;

    USART_DIV = ((handle.clock_speed / handle.oversampling)/handle.baud_rate);

    uint32_t usart_mantissa = (int) USART_DIV;
    float usart_fraction = USART_DIV - ((float)usart_mantissa);
    usart_fraction = (int)((usart_fraction * handle.oversampling) + 0.5);
    if(usart_fraction == handle.oversampling) {usart_mantissa++; usart_fraction = 0;}
    handle.usart_type ->BRR = ((usart_mantissa << 4) | ((int) usart_fraction << 0));
    // BRR should not be "OR"ed because we do not want previous values from
    // the previous transmission
    
    if(handle.oversampling == 8.0) handle.usart_type -> CR1 |= (1<<15);
    else handle.usart_type ->CR1 &= ~(1u << 15);

    handle.usart_type -> CR1 |= (1 << 3);
    handle.usart_type -> CR1 |= (1 << 13);


    while(*(handle.text) != '\0'){
        while(!((handle.usart_type ->SR) & (1 << 7))){}
        handle.usart_type -> DR = *(handle.text);
        (handle.text)++;
    }
}

void SPI_init(SPI_Handle_t handle){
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

   uint32_t alternate_function_mask;

    if(handle.SPI_type == SPI1){
        RCC -> APB2ENR |= (1u << 12);
        alternate_function_mask = GPIO_ALTERNATE_FUNC_AF5;
    }

    else if(handle.SPI_type == SPI2){
        RCC -> APB1ENR |= (1u << 14);
        alternate_function_mask = GPIO_ALTERNATE_FUNC_AF5;
    }

    else if(handle.SPI_type == SPI3){
        RCC -> APB1ENR |= (1u << 15);
        alternate_function_mask = GPIO_ALTERNATE_FUNC_AF6;
    }

    else return;

    // clock port initialization
    GPIO_init(handle.clk_port, handle.clk_pin,GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function_mask);
    
    GPIO_init(handle.MOSI_port, handle.MOSI_pin,GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function_mask);
    if(handle.MISO_port != NULL){
        GPIO_init(handle.MISO_port, handle.MISO_pin,GPIO_PORT_MODE_AF,
            GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
            GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function_mask);
    }
    GPIO_init(handle.CS_port, handle.CS_pin,GPIO_PORT_MODE_AF,
        GPIO_PORT_OUTPUT_TYPE_PP, GPIO_PORT_OUTPUT_SPEED_HIGH,
        GPIO_PORT_PULLUP_PULLDOWN_NO, alternate_function_mask);
    

    uint16_t MASK_frame;

    // master/slave selection
    handle.SPI_type -> CR1 &= ~(1u << 2);
    handle.SPI_type -> CR1 |= (handle.master_slave << 2);
    
    // data frame format selection
    if(handle.data_frame_format == 8) MASK_frame &= ~(1u << 11);
    else if(handle.data_frame_format == 16) MASK_frame |= (1u << 11);
    else return;
    handle.SPI_type -> CR1 &= ~(1u << 11);
    handle.SPI_type -> CR1 |= MASK_frame;

    // MSB first / LSB first
    handle.SPI_type -> CR1 &= ~(1u << 7);
    handle.SPI_type -> CR1 |= (handle.bit_direction << 7);

    // software slave management
    // we set the SSM as 1 so that
    // NSS input is controlled by SSI
    // It can stay as master by setting the SSI bit as 1
    // while the pin becomes 0 to select the peripheral
    handle.SPI_type -> CR1 |= (1u << 9);
    handle.SPI_type -> CR1 |= (1u << 8);

    // clock divider
    handle.SPI_type ->CR1 &= ~(0b111u << 3);
    handle.SPI_type ->CR1 |= (handle.clock_divider << 3);

    // clock polarity
    handle.SPI_type -> CR1 &= ~(1u << 1);
    handle.SPI_type -> CR1 |= (handle.clk_polarity << 1);

    // clock phase
    handle.SPI_type -> CR1 &= ~(1u << 0);
    handle.SPI_type -> CR1 |= (handle.clk_phase << 0);

    // peripheral enabled
    handle.SPI_type ->CR1 |= (1u << 6); 

}

