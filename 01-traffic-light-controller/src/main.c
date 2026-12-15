/*
 * Engineering portfolio: Kairos C. Jamerson
 * © 2025–2026 Kairos C. Jamerson — original contributions only.
 * All rights reserved in original contributions; course starter code,
 * third-party material and any collaborators retain their respective rights.
 * Published for portfolio review; see the repository README for details.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "TM4C1294NCPDT.h"
#include "MyDefines.h"

#include "TrafficLED.h"

void DelayMs(int ms);   // Software Delay Function
void Setup_GPIO(void);

int main(void)
{
    // Place your initialization/startup code here (e.g. Setup_GPIO() )
    Setup_GPIO();

    // Initial state: East-West direction is Red, all others OFF
    //Turn OFF all LEDs
    GPIOB_AHB->DATA &=      ~_PIN4; //OUT/POS
    GPIOB_AHB->DATA &=      ~_PIN5; //OUT/POS
    GPIOK->DATA     |=       _PIN0; //OUT/NEG
    GPIOK->DATA     &=      ~_PIN1; //OUT/POS
    GPIOK->DATA     &=      ~_PIN2; //OUT/POS
    GPIOK->DATA     |=       _PIN3; //OUT/NEG

    //Turn ON  EW_RED (PK3 = 0)
    GPIOK->DATA  &=   ~_PIN3;

    while (1) {
        // Place your application code here
        // North-South Cycle
        //Set NS_RED OFF (PK0 = 1)
        GPIOK->DATA |=   _PIN0;

        //Call each NS_function()
        northSouthGreen();
        northSouthYellow();
        northSouthBlinkingYellow();

        //Set NS_RED ON; (PK0 = 0)
        GPIOK->DATA  &=   ~_PIN0;

        //Delay for 1,000 ms          // Red for 1 second
        DelayMs(1000);

        // East-West Cycle
        //Set EW_RED OFF; (PK3 = 1)
        GPIOK->DATA  |=    _PIN3;

        //Call each EW_function()
        eastWestGreen();
        eastWestYellow();
        eastWestBlinkingYellow();

        //Set EW_RED ON; (PK3 = 0)
        GPIOK->DATA  &=   ~_PIN3;

        //Delay for 1,000 ms          // Red for 1 second
        DelayMs(1000);

    }
}
//------------------------------------------------------------------------------
/*
Device      Port.Pins       DIR     DriveMode
NS_GREEN    PortB.Pin4      OUT/POS
NS_YELLOW   PortB.Pin5      OUT/POS
NS_RED      PortK.Pin0      OUT/NEG
EW_GREEN    PortK.Pin1      OUT/POS
EW_YELLOW   PortK.Pin2      OUT/POS
EW_RED      PortK.Pin3      OUT/NEG

Port B: 4,5
Port K: 0,1,2,3
*/
void Setup_GPIO(void)
{
    // Configure GPIOs
    // 1. Enable Clock to the GPIO Modules (SYSCTL->RCGCGPIO |= (_PORTs);)
    SYSCTL->RCGCGPIO |= (_PORTB | _PORTK);
    // allow time for clock to stabilize (SYSCTL->PRGPIO & (_PORTs))
    while ((SYSCTL->PRGPIO & (_PORTB | _PORTK)) != (_PORTB | _PORTK)) {};
    // 2. Unlock GPIO only PD7, PF0 on TM4C123G; PD7, PE7 on TM4C1294 (GPIOx->LOCK = 0x4C4F434B; and GPIOx->CR = _PINs;)
    // 3. Set Analog Mode Select bits for each Port (GPIOx->AMSEL = _PINs; 0=digital, 1=analog)
    // 4. Set Port Control Register for each Port (GPIOx->PCTL = PMCn << _PTCL_PINn, check the PCTL table)
    // 5. Set Alternate Function Select bits for each Port (GPIOx->AFSEL = _PINs; 0=regular I/O, 1=PCTL peripheral)
    // 6. Set Output pins for each Port (Direction of the Pins: GPIOx->DIR = _PINs; 0=input, 1=output)
    GPIOB_AHB->DIR = _PIN4 | _PIN5;
    GPIOK->DIR = _PIN0 | _PIN1 | _PIN2 | _PIN3;

    // 7. Set PUR bits (internal Pull-Up Resistor), PDR (Pull-Down Resistor), ODR (Open Drain) for each Port (0: disable, 1=enable)

    // 8. Set Digital ENable register on all port.pins (GPIOx->DEN = _PINs; 0=disable, 1=enable)
    GPIOB_AHB->DEN = _PIN4 | _PIN5;
    GPIOK->DEN = _PIN0 | _PIN1 | _PIN2 | _PIN3;
}
//------------------------------------------------------------------------------
// Delay ms milliseconds (1605: 16MHz TM4C1294 CPU Clock)
void DelayMs(int ms)
{
    volatile int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 1605; j++) {}   // // Do nothing for 1ms
}
