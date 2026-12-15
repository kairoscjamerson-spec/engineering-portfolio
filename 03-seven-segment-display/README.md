# Seven-Segment Display and Counter

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic laboratory project | Cal State LA | April 14, 2025**

## Objective
The goal of this lab was to interface a single-digit seven-segment display with a TI Tiva LaunchPad and implement a hexadecimal counter.

## Implementation
- Used GPIO output bitmasks and a lookup table to display digits 0–9 and letters A–F.
- Implemented pushbutton-controlled increment (SW2) and reset (SW1) functions.
- Used edge detection to distinguish individual button presses.

## Testing and troubleshooting
During the lab, segment mapping issues were corrected by checking the bitmask patterns. The code uses a nominal 20 ms polling delay; I still need to verify its effectiveness against switch bounce.

## Result
The lab demonstration showed the hexadecimal display, counting and reset functions working.

**Skills:** Embedded C, GPIO, bitwise operations, lookup tables, display interfacing and debugging.

**Scope:** Educational laboratory prototype. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Reviewed application source: [`src/main.c`](src/main.c).

## Firmware revision — December 13, 2026
Updated three comments to clarify the hexadecimal lookup table, reset and increment operations. Executable logic is preserved. Static review confirms the counter stays within the lookup table range and the decimal point remains off. I have not run a new compilation or hardware test.

Target: TM4C1294NCPDT. Course-provided starter material and external headers (TM4C1294NCPDT.h and MyDefines.h) are required; this is not a standalone build package.
