# Logic Gates and Digital Waveform Testing

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Academic group laboratory work | EE 2449 — Digital Logic Laboratory | Cal State LA | September 28, 2023**

## Objective
In this group lab, we compared circuit outputs with Boolean truth tables and oscilloscope waveforms.

## Laboratory implementation
- We used a 7493 ripple counter to generate changing logic inputs.
- We worked with 74-series logic ICs, including AND, NAND, OR, NOR, XOR and inverter functions.
- We observed output waveforms as logic ICs were changed and compared circuit behavior with expected truth-table values.

## Reference truth table
The following expected values illustrate the Boolean functions studied in the laboratory. They are theoretical reference values, not a newly collected measurement dataset.

| X | Y | AND | NAND | OR | NOR | XOR | XNOR |
|---|---|---|---|---|---|---|---|
| 0 | 0 | 0 | 1 | 0 | 1 | 0 | 1 |
| 0 | 1 | 0 | 1 | 1 | 0 | 1 | 0 |
| 1 | 0 | 0 | 1 | 1 | 0 | 1 | 0 |
| 1 | 1 | 1 | 0 | 1 | 0 | 0 | 1 |

## Results and limitations
We observed different oscilloscope outputs as we changed the ICs. Looking back at the original report, the captured results needed clearer organization and labeling. I do not have a complete set of recorded measurements for every gate.

## Skills demonstrated
Digital IC interfacing, Boolean logic, waveform observation, truth-table comparison and breadboard testing.

## Scope
This was a group lab. I have not included the original images or full lab instructions.
