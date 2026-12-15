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

void Doorbell(void);
void RoomLightingControl(void);
void StairwallLightingControl(void);

void DelayMs(int ms);   // Software Delay Function
void Setup_GPIO(void);

int main()
{
    // Place your initialization/startup code here (e.g. Setup_GPIO() )
    Setup_GPIO();

    // Turn off LED2 here
    GPIOD_AHB->DATA |=   _PIN2; //OUT/NEG

    while (1) {
        Doorbell();
        RoomLightingControl();
        StairwallLightingControl();

        DelayMs(20);
    }
}
//------------------------------------------------------------------------------
void Doorbell()
{
    // Place your application code here
    // SW1 Pressed
    if ((GPIOE_AHB->DATA & _PIN1) == 0) {
        //True = Buzzer on (OUT/POS)
        GPIOD_AHB->DATA &= ~ _PIN0;
    } else {
        //False = Buzzer off (OUT/POS)
        GPIOD_AHB->DATA |=   _PIN0;
    }
}
//------------------------------------------------------------------------------
void RoomLightingControl()
{
    // Place your application code here
    //variables
    static bool prevSW2 = true;

    //read the current states for SW2
    bool currSW2 = (GPIOE_AHB->DATA & _PIN2) == 0;

    //if a falling edge occurs on SW2
    if (prevSW2 && !currSW2) {
        //toggle (^=) LED1 (PD1 (OUT/POS))
        GPIOD_AHB->DATA ^=  _PIN1;
    }

    //update the previous states from the current states for SW2
    prevSW2 = currSW2;

}
//------------------------------------------------------------------------------
void StairwallLightingControl()
{
    // Place your application code here
    //variables
    static bool prevSW3 = true;
    static bool prevSW4 = true;

    //read the current states for SW3 and SW4
    bool currSW3, currSW4;

    currSW3 = GPIOB_AHB->DATA & (_PIN2);
    currSW4 = GPIOB_AHB->DATA & (_PIN3);

    if ((prevSW3 == true && currSW3 == false) || (prevSW4 == true && currSW4 == false)) {
        GPIOD_AHB->DATA = GPIOD_AHB -> DATA ^ (_PIN2);
    }

    //update the previous states from the current states for SW3 and SW4
    prevSW3 = currSW3;
    prevSW4 = currSW4;

}
//------------------------------------------------------------------------------
/*
Device      Port.Pins       DIR     DriveMode
SW1         PortE.Pin1      IN/POS  PDR
SW2         PortE.Pin2      IN/POS  PDR
SW3         PortB.Pin2      IN/NEG  PUR
SW4         PortB.Pin3      IN/NEG  PUR
Buzzer      PortD.Pin0      OUT/POS
LED1        PortD.Pin1      OUT/POS
LED2        PortD.Pin2      OUT/NEG

PortE: 1,2
PortB: 2,3
PortD: 0,1,2
*/

void Setup_GPIO()
{
    // Configure GPIOs
    // 1. Enable Clock to the GPIO Modules (SYSCTL->RCGCGPIO |= (_PORTs);)
    SYSCTL->RCGCGPIO |= ( _PORTE | _PORTB | _PORTD );
    // allow time for clock to stab                                    ilize (SYSCTL->PRGPIO & (_PORTs))
    while ((SYSCTL->PRGPIO & ( _PORTE | _PORTB | _PORTD )) != ( _PORTE | _PORTB | _PORTD )) {};
    // 2. Unlock GPIO only PD7, PF0 on TM4C123G; PD7, PE7 on TM4C1294 (GPIOx->LOCK = 0x4C4F434B; and GPIOx->CR = _PINs;)
    // 3. Set Analog Mode Select bits for each Port (GPIOx->AMSEL = _PINs; 0=digital, 1=analog)
    // 4. Set Port Control Register for each Port (GPIOx->PCTL = PMCn << _PTCL_PINn, check the PCTL table)
    // 5. Set Alternate Function Select bits for each Port (GPIOx->AFSEL = _PINs; 0=regular I/O, 1=PCTL peripheral)
    // 6. Set Output pins for each Port (Direction of the Pins: GPIOx->DIR = _PINs; 0=input, 1=output)
    GPIOD_AHB->DIR = _PIN0 | _PIN1 | _PIN2;

    // 7. Set PUR bits (internal Pull-Up Resistor), PDR (Pull-Down Resistor), ODR (Open Drain) for each Port (0: disable, 1=enable)
    GPIOE_AHB->PDR = _PIN1 | _PIN2;
    GPIOB_AHB->PUR = _PIN2 | _PIN3;

    // 8. Set Digital ENable register on all port.pins (GPIOx->DEN = _PINs; 0=disable, 1=enable)
    GPIOE_AHB->DEN = _PIN1 | _PIN2;
    GPIOB_AHB->DEN = _PIN2 | _PIN3;
    GPIOD_AHB->DEN = _PIN0 | _PIN1 | _PIN2;
}
//------------------------------------------------------------------------------
// Delay ms milliseconds (1605: 16MHz TM4C1294 CPU Clock)
void DelayMs(int ms)
{
    volatile int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 1605; j++) {}   // // Do nothing for 1ms
}
