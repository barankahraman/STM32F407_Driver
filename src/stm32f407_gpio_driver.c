#include "stm32f407_gpio_driver.h"
#include "stm32f407_comm_driver.h"
#include "stm32f407xx.h"

void GPIO_init(GPIO_TypeDef *port, uint8_t pin_number,
    uint8_t pin_mode, uint8_t output_type, uint8_t output_speed,
    uint8_t gpio_pull, uint32_t pin_alternate_func){


    GPIO_Handle port_handle;
    uint32_t MASK;

    if(port == GPIOA) MASK = (1u << 0);
    else if(port == GPIOB) MASK = (1u << 1);
    else if(port == GPIOC) MASK = (1u << 2);
    else if(port == GPIOD) MASK = (1u << 3);
    else if(port == GPIOE) MASK = (1u << 4);
    else if(port == GPIOF) MASK = (1u << 5);
    else if(port == GPIOG) MASK = (1u << 6);
    else if(port == GPIOH) MASK = (1u << 7);
    else if(port == GPIOI) MASK = (1u << 8);
    else return;

    RCC -> AHB1ENR |= MASK; 
    
    port_handle.specs.pin_no = pin_number;
    port_handle.specs.gpio_mode = pin_mode;
    port_handle.specs.gpio_output_type = output_type;
    port_handle.specs.gpio_output_speed = output_speed;
    port_handle.specs.gpio_pull_up_down = gpio_pull;
    port_handle.specs.gpio_alternate_function_no = pin_alternate_func;



    port  -> MODER &= ~(0b11u << (port_handle.specs.pin_no)*2);
    port  -> MODER |= ((port_handle.specs.gpio_mode) << (port_handle.specs.pin_no)*2);

    port -> OTYPER &= ~(1u << port_handle.specs.pin_no);
    port -> OTYPER |= ((port_handle.specs.gpio_output_type)<<port_handle.specs.pin_no);

    port -> OSPEEDR &= ~(0b11u << (port_handle.specs.pin_no)*2);
    port -> OSPEEDR |= ((port_handle.specs.gpio_output_speed) << (port_handle.specs.pin_no)*2);

    port -> PUPDR &= ~(0b11u << (port_handle.specs.pin_no)*2);
    port -> PUPDR |= ((port_handle.specs.gpio_pull_up_down) << (port_handle.specs.pin_no)*2);

    if(pin_alternate_func != 0b11111u)
        {
            if(port_handle.specs.pin_no <= 7){
            port -> AFR[0] &= ~(0b1111u << ((port_handle.specs.pin_no)%8)*4);
            port -> AFR[0] |= ((port_handle.specs.gpio_alternate_function_no) << ((port_handle.specs.pin_no)%8)*4);
        }
        else{
            port -> AFR[1] &= ~(0b1111u << ((port_handle.specs.pin_no)%8)*4);
            port -> AFR[1] |= ((port_handle.specs.gpio_alternate_function_no) << ((port_handle.specs.pin_no)%8)*4);
        }
    }

}

void Output_pin_set(GPIO_TypeDef *port, uint8_t pin){
    GPIO_init(
        port,pin,GPIO_PORT_MODE_OUTPUT,GPIO_PORT_OUTPUT_TYPE_PP,
        GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);

    port -> BSRR = (BIT_SET << pin);
}

void Output_pin_reset(GPIO_TypeDef *port, uint8_t pin){
    GPIO_init(
        port,pin,GPIO_PORT_MODE_OUTPUT,GPIO_PORT_OUTPUT_TYPE_PP,
        GPIO_PORT_OUTPUT_SPEED_HIGH, GPIO_PORT_PULLUP_PULLDOWN_NO, GPIO_ALTERNATE_FUNC_NO);

    port -> BSRR = ~(BIT_SET << pin);
}

// Desiging a delay function
// using 24 bit down counter called SysTick

// down counter decreases its value by every clock cycle

// we have 16Mhz clock
// One clock cycle takes 62.5 ns so we need 16000 clock cycles
// to reach 1 ms, so up to 15999

// SysTick has 4 registers
// CTRL = Control and status register

// LOAD = Reload value register
// This register stores the value from which 
// the counter starts counting down.
// Its value remains unchanged during counting.

// VAL = Current counter value register
// This register contains the current value of the counter.

// CALIB  = Calibration value register


//CTRL REG:

/*

Bit	Name	    Purpose
16	COUNTFLAG	Indicates that the counter 
                has reached zero since the last read

2	CLKSOURCE	Selects the clock source
1	TICKINT	    Enables the SysTick interrupt
0	ENABLE	    Enables the counter

*/

void Systick_init(void){
    
    SysTick -> CTRL = 0; // so that when it is called during counting
                         // it refreshes everything
    
    SysTick -> LOAD = 15999U; // counts down every clock cycle
    SysTick -> VAL = 0;
/*
    SysTick -> CTRL |= (1U << 2); // clk source is processor clock
    SysTick -> CTRL |= (1U << 1); // an interrupt occurs
    SysTick -> CTRL |= (1U << 0); // enable counter
*/
    SysTick -> CTRL = (1U << 2) | 
                      (1U << 1) | 
                      (1U << 0);
}

// now we need to keep track of how many ms has passed

static volatile uint32_t ms_ticks = 0;
// static keeps the variable private to this driver file
// because it is not used inside a function and
// it has a different purpose

// it changes outside the main program's execution
// because I increase it inside the interrupt
// Without volatile, the loop could become an infinite loop 
// because the compiler may reuse the outdated value.
// tell the compiler that this variable can change unexpectedly 
// and that it must perform each requested read.


void SysTick_Handler(void){// startup  vector table

    ms_ticks++;
}

void delay_ms(uint32_t milliseconds){
    
    uint32_t current = ms_ticks;

    while(ms_ticks - current < milliseconds){
        // reason of using < is that if processor misses the exact
        // milliseconds then I have to wait for the ms
        __WFI(); // wait for interrupt
        // WFI stands for Wait For Interrupt.
        // that allows the processor to enter a low-power sleep state 
        // until an interrupt or another qualifying wake-up event occurs
    }
}


