# Seven-Segment Display and Counter

**Academic laboratory project | Cal State LA | April 14, 2025**

## Objective
Interface a single-digit seven-segment display with a TI Tiva LaunchPad and implement a hexadecimal counter.

## Implementation
- Used GPIO output bitmasks and a lookup table to display digits 0–9 and letters A–F.
- Implemented pushbutton-controlled increment (SW2) and reset (SW1) functions.
- Used edge detection to distinguish individual button presses.

## Testing and troubleshooting
Corrected segment mapping issues by checking bitmask patterns. Addressed switch debouncing with a 20 ms delay.

## Result
Successfully demonstrated hexadecimal display, counting and reset functions.

**Skills:** Embedded C, GPIO, bitwise operations, lookup tables, display interfacing and debugging.

**Scope:** Educational laboratory prototype. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Full source code is not currently published.
