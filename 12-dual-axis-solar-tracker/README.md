# Dual-Axis Solar Tracker — Embedded Control Development

> **Portfolio documentation: Kairos C. Jamerson | © 2026 in original contributions.** All rights reserved in my original contributions; collaborator and third-party rights are unaffected. See the [portfolio ownership notice](../README.md).

**Status:** In development | **Development log:** December 15, 2026

## Overview
Independent development of tracking firmware using the KEYESTUDIO KS0530 DIY solar tracking kit as a hardware platform. The objective is to use four light-sensor inputs and two servo motors to orient the tracker toward stronger illumination. This is a commercial hardware kit; the independent work concerns the control logic and its eventual implementation and validation, not original circuit-board design.

## Technical focus
- Analog sensor acquisition and relative light-intensity comparisons
- Independent horizontal and vertical control
- Incremental servo position updates and position constraints
- Deadband-based control to reduce unnecessary movement near balance
- Embedded firmware development and planned hardware validation

## Development record — December 14–15, 2026

[Read the complete development log, Revision 02](DEVELOPMENT_LOG.md) — handwritten lesson notes, timing calculations, component interfaces, solar charging concept, retrospective technical corrections, independent control-design exercises and pending validation. Lessons 1–10 were reviewed; practical bench results are not yet verified.

## Development progress — December 15, 2026
The design exercises completed to date explored comparing opposing light readings, separating the two control axes, incrementing or decrementing servo position according to the direction of the imbalance, and constraining a conceptual horizontal position to 0–180 degrees.

An earlier four-corner sensor model was used to reason about sums of opposing sensor groups. The kit's recorded sensor arrangement is instead left/right/front/back; the firmware should use the actual sensor arrangement rather than assume the earlier model applies directly.

The next design exercise is adding a tolerance (deadband) to prevent small differences in readings from repeatedly triggering movement. A threshold of 20 ADC counts is an initial candidate, not a calibrated value.

## Recorded hardware interface
The following assignments were recorded during the kit review. They have not yet been independently verified on the assembled hardware.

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
This entry documents design reasoning in progress. No complete firmware, successful tracking demonstration, measured performance, or completed hardware validation is claimed at this stage. Source code and test evidence will be added after review.
