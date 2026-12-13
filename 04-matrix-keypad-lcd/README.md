# Matrix Keypad and LCD Interface

**Academic laboratory project | Cal State LA | April 21, 2025**

## Objective
Interface a 4×4 matrix keypad and a 16×2 character LCD with a TI Tiva LaunchPad.

## Implementation
- Scanned keypad rows and columns through GPIO.
- Used a character lookup table to decode keypresses.
- Updated the LCD with numeric input and implemented special-key functions: `*` multiplies the value by 100 and `#` resets it to zero.
- Used input state tracking to avoid unintended repeated keypresses.

## Testing and troubleshooting
Resolved initial keypad debouncing problems through state tracking and addressed LCD timing synchronization with delays.

## Result
Demonstrated keypad decoding, real-time numeric display and special-key responses.

**Skills:** Embedded C, GPIO, matrix scanning, LCD interfacing, lookup tables, input handling and hardware/software debugging.

**Scope:** Educational laboratory prototype. This summary is adapted from my 2025 lab report. [Original hardware photographs](../academic-project-gallery.jpg) are available in the project gallery. Full source code is not currently published.
