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

void DelayMs(int ms);   // Software Delay Function
void SegDisplay(uint8_t d);
void Setup_GPIO(void);

// Hexadecimal seven-segment lookup table (0-F)
char SevenSeg[] = { 0x3f,   // 0
                    0x06,   // 1
                    0x5B,   // 2
                    0x4F,   // 3
                    0x66,   // 4
                    0x6D,   // 5
                    0x7D,   // 6
                    0x07,   // 7
                    0x7F,   // 8
                    0x6F,   // 9
                    0x77,   // A
                    0x7C,   // B
                    0x39,   // C
                    0x5E,   // D
                    0x79,   // E
                    0x71,   // F

                  };

int main()
{
    //variables
    static bool prevSW2 = true;
    static int count = 0;

    Setup_GPIO();

    while (1) {
        // Read current switch states
        bool currSW1, currSW2;

        currSW1 = (GPIOJ_AHB->DATA & _PIN0); // SW1
        currSW2 = (GPIOJ_AHB->DATA & _PIN1); // SW2

        // Reset counter when SW1 is pressed
        if (!currSW1) {
            // clear count to 0
            count = 0;
        }
        else if (prevSW2 == true && !currSW2) {
            // Increase count by 1
            count++;
            // range from 0-F
            if (count > 15) {
                // clear count to 0
                count = 0;
            }
        }
        // update the previous states from the current states for SW2
        prevSW2 = currSW2;
        // display count value from 0-F on 7-seg display
        SegDisplay(count);
        // delay for 20 ms
        DelayMs(20);
    }
}
//------------------------------------------------------------------------------
void SegDisplay(uint8_t d)
{
    char seg = SevenSeg[d];
    //bool showDot;

    // Clear all segments first
    GPIOL->DATA &= ~(_PIN0 | _PIN1 | _PIN2 | _PIN3 | _PIN4 | _PIN5);
    GPIOF_AHB->DATA &= ~(_PIN1 | _PIN2);

    // Set segments according to the pattern
    // Segments a-f are on Port L, g and dp are on Port F
    if (seg & 0x01) GPIOL->DATA |= _PIN0; // a
    if (seg & 0x02) GPIOL->DATA |= _PIN1; // b
    if (seg & 0x04) GPIOL->DATA |= _PIN2; // c
    if (seg & 0x08) GPIOL->DATA |= _PIN3; // d
    if (seg & 0x10) GPIOL->DATA |= _PIN4; // e
    if (seg & 0x20) GPIOL->DATA |= _PIN5; // f
    if (seg & 0x40) GPIOF_AHB->DATA |= _PIN1; // g
    // Decimal point (dp) is controlled separately if needed
    //if (showDot) {
        //GPIOF_AHB->DATA |= _PIN2;  // turn ON decimal point
    //} else {
        //GPIOF_AHB->DATA &= ~_PIN2; // turn OFF decimal point
    //}
}

//------------------------------------------------------------------------------
/*
Device      Port.Pins       DIR         DriveMode
Seg-a       PortL.Pin0      OUT/POS
Seg-b       PortL.Pin1      OUT/POS
Seg-c       PortL.Pin2      OUT/POS
Seg-d       PortL.Pin3      OUT/POS
Seg-e       PortL.Pin4      OUT/POS
Seg-f       PortL.Pin5      OUT/POS
Seg-g       PortF.Pin1      OUT/POS
Seg-dp      PortF.Pin2      OUT/POS
SW1         PortJ.Pin0      IN/NEG      PUR
SW2         PortJ.Pin1      IN/NEG      PUR

Port L: 0,1,2,3,4,5
Port F: 1,2
Port J: 0,1
*/

void Setup_GPIO(void)
{
    // Configure GPIOs
    // 1. Enable Clock to the GPIO Modules (SYSCTL->RCGCGPIO |= (_PORTs);)
    SYSCTL->RCGCGPIO |= ( _PORTL | _PORTF | _PORTJ );
    // allow time for clock to stabilize (SYSCTL->PRGPIO & (_PORTs))
    while((SYSCTL->PRGPIO & ( _PORTL | _PORTF | _PORTJ )) != ( _PORTL | _PORTF | _PORTJ )){};
    // 2. Unlock GPIO only PD7, PF0 on TM4C123G; PD7, PE7 on TM4C1294 (GPIOx->LOCK = 0x4C4F434B; and GPIOx->CR = _PINs;)
    // 3. Set Analog Mode Select bits for each Port (GPIOx->AMSEL = _PINs; 0=digital, 1=analog)
    // 4. Set Port Control Register for each Port (GPIOx->PCTL = PMCn << _PTCL_PINn, check the PCTL table)
    // 5. Set Alternate Function Select bits for each Port (GPIOx->AFSEL = _PINs; 0=regular I/O, 1=PCTL peripheral)
    // 6. Set Output pins for each Port (Direction of the Pins: GPIOx->DIR = _PINs; 0=input, 1=output)
    GPIOL->DIR = _PIN0 | _PIN1 | _PIN2 | _PIN3 | _PIN4 | _PIN5;
    GPIOF_AHB->DIR = _PIN1 | _PIN2;

    // 7. Set PUR bits (internal Pull-Up Resistor), PDR (Pull-Down Resistor), ODR (Open Drain) for each Port (0: disable, 1=enable)
    GPIOJ_AHB->PUR = _PIN0 | _PIN1;

    // 8. Set Digital ENable register on all port.pins (GPIOx->DEN = _PINs; 0=disable, 1=enable)
    GPIOL->DEN = _PIN0 | _PIN1 | _PIN2 | _PIN3 | _PIN4 | _PIN5;
    GPIOF_AHB->DEN = _PIN1 | _PIN2;
    GPIOJ_AHB->DEN = _PIN0 | _PIN1;
}
//------------------------------------------------------------------------------
// Delay ms milliseconds (16MHz CPU Clock)
void DelayMs(int ms)
{
    volatile int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 1605; j++) {} // Do nothing for 1ms
}
