# Dual-Axis Solar Tracker — Embedded Control Development

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Status:** In development | **Development log:** December 16, 2026

## Overview
I'm using the KEYESTUDIO KS0530 solar tracking kit to develop my own control firmware. My goal is to use four light sensors and two servos to orient the panel toward stronger illumination. I'm working out the logic before implementing and testing it on the hardware. The kit provides the hardware; I'm not claiming its PCB design as my own.

## Technical focus
- Analog sensor acquisition and relative light-intensity comparisons
- Independent horizontal and vertical control
- Incremental servo position updates and position constraints
- Deadband-based control to reduce unnecessary movement near balance
- Embedded firmware development and planned hardware validation

## Development record — December 14–16, 2026

[Read my development log, Revision 04](DEVELOPMENT_LOG.md) — handwritten lesson notes, timing calculations, component interfaces, solar charging concept, retrospective technical corrections, independent control-design exercises and pending validation. I've reviewed lessons 1–10 and have not yet verified the integrated system on the bench.

## Development progress — December 15, 2026
So far, I've worked through how to compare opposing light readings, control each axis independently and adjust the stored servo position based on the difference. I've also considered 0–180 degrees as provisional horizontal bounds.

I initially used a four-corner sensor model to work through the comparison logic. The kit's recorded sensor arrangement is left/right/front/back, so I need to use that arrangement when implementing the firmware.

I'm now working on a deadband so the servos don't constantly move in response to small differences. I'm considering 20 ADC counts as a starting threshold, but I haven't calibrated it yet.

## Development progress — December 16, 2026
I established a provisional signed-error controller with a 20-count deadband, strict threshold comparisons (hold at ±20), independent one-degree updates, and candidate position bounds of X 0–180° and Y 0–90°. I attempted an independent firmware draft and identified integration problems during guided static review. My next checkpoint is correcting the global declarations before completing setup and loop. Compilation, sensor polarity, safe travel, movement direction and hardware performance remain unverified.

## Recorded hardware interface
I recorded these assignments while reviewing the kit. I still need to verify them on the assembled hardware.

| Device | Arduino pin | Initial position |
| --- | --- | --- |
| Left light sensor | A0 | — |
| Right light sensor | A1 | — |
| Back light sensor | A2 | — |
| Front light sensor | A3 | — |
| Lower servo | D9 | 90° |
| Upper servo | D10 | 10° |

Actual direction of travel, safe mechanical limits, sensor polarity and appropriate tolerance remain to be verified.

## Planned validation
- Record raw sensor readings under balanced and uneven lighting.
- Verify each servo independently and establish safe mechanical travel.
- Check whether each control axis moves in the intended direction.
- Evaluate behavior near the deadband and at travel limits.
- Record observations, faults, corrections and repeatable test results.

## Evidence and limitations
The project is at the initial firmware-integration stage. I have not completed the firmware or demonstrated integrated tracking, and I don't have measured performance data yet. I'll add my source code and test results as development continues.
