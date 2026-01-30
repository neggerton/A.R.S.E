#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "shield_oled.h"
#include "clock_config.h"
#include "fsl_gpio.h"
#include "fsl_debug_console.h"
/* TODO: insert other include files here. */
volatile bool lock = false;
int choice=0;
/* TODO: insert other definitions and declarations here. */
void GPIO0_INT_0_IRQHANDLER(void) {
    uint32_t pin_flags0 = GPIO_GpioGetInterruptChannelFlags(GPIO0, 0U);
    if (lock) {
        GPIO_GpioClearInterruptChannelFlags(GPIO0, pin_flags0, 0U);
        #if defined __CORTEX_M && (__CORTEX_M == 4U)
            __DSB();
        #endif
        return;
    }

    lock = true;
    if (pin_flags0 & (1U << SHIELD__SW3_GPIO_PIN))
        choice = 3;
    GPIO_GpioClearInterruptChannelFlags(GPIO0, pin_flags0, 0U);
    #if defined __CORTEX_M && (__CORTEX_M == 4U)
        __DSB();
    #endif
}
void GPIO3_INT_0_IRQHANDLER(void) {
    uint32_t pin_flags0 = GPIO_GpioGetInterruptChannelFlags(GPIO3, 0U);
    if (lock) {
        GPIO_GpioClearInterruptChannelFlags(GPIO3, pin_flags0, 0U);
        #if defined __CORTEX_M && (__CORTEX_M == 4U)
            __DSB();
        #endif
        return;
    }

    lock = true;
    if (pin_flags0 & (1U << SHIELD__SW2_GPIO_PIN))
        choice = 2;
    else if (pin_flags0 & (1U << SHIELD__SW4_GPIO_PIN))
        choice = 4;
    GPIO_GpioClearInterruptChannelFlags(GPIO3, pin_flags0, 0U);
    #if defined __CORTEX_M && (__CORTEX_M == 4U)
        __DSB();
    #endif
}
void GPIO4_INT_0_IRQHANDLER(void) {
    uint32_t pin_flags0 = GPIO_GpioGetInterruptChannelFlags(GPIO4, 0U);
    if (lock) {
        GPIO_GpioClearInterruptChannelFlags(GPIO4, pin_flags0, 0U);
        #if defined __CORTEX_M && (__CORTEX_M == 4U)
            __DSB();
        #endif
        return;
    }
    lock = true;
    if (pin_flags0 & (1U << SHIELD__SW1_GPIO_PIN))
        choice = 1;
    GPIO_GpioClearInterruptChannelFlags(GPIO4, pin_flags0, 0U);
    #if defined __CORTEX_M && (__CORTEX_M == 4U)
        __DSB();
    #endif
}
/*
 * @brief   Application entry point.
 */
int main(void) {
    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    CLOCK_SetClkDiv(kCLOCK_DivFlexcom2Clk, 1u);
    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM2);
    SDK_DelayAtLeastUs(1000000, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    OLED_Init();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    BOARD_InitDebugConsole();
#endif
  int count=0;
  bool item=true;
  int type;
  bool gamemode=true;

    while(1) {

    	if (item){

    		//something something pin read here then if statements for types 0-3 to classify
    		type=1;
    		choice=0;
    		if(gamemode){
    			OLED_Reset();
    			OLED_Print("What type of rubbish do you think it is? \n1.Paper/Cardboard \n2.Plastic \n3.Cans/Tins \n4.Non-Recyclables");
    			while(choice==0){

    			}

    	if(type==choice){
    		//output happy buzz here
    		OLED_Reset();
    		count++;
    		OLED_Print("%d",count);
    		SDK_DelayAtLeastUs(5000000, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    	}
    	if(type!=choice){
    		//output angry stuff here
    	}

    	lock=false;

		}
    		
    		switch(type){
    		case 1:
    			//rotate 90 degrees
    			//drop flap
    			//rotate back
    		case 2:
    			//rotate 180 degrees
    			//drop flap
    			//rotate back
    		case 3:
    			//rotate 270 degrees
    			//drop flap
    			//rotate back
    		case 4:
    			//rotate 360 degrees
    			//drop flap
    			//rotate back
    		}
    	
    		}
    	}}
        /* 'Dummy' NOP to allow source level single stepping of
            tight while() loop */

