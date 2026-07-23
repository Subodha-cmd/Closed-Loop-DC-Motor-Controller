# Fully Analog PID DC Motor Speed Controller

A closed-loop DC motor speed controller built **entirely from discrete analog components** — no microcontroller, no digital processing. The system uses op-amp based Proportional, Integral, and Derivative stages, a triangular-wave PWM generator, and a charge-pump frequency-to-voltage converter to regulate motor speed in real time.

> Module: Electronic Circuit Design (EN2111) — University of Moratuwa, Department of Electronic and Telecommunication Engineering
> Group 04

---

## Table of Contents

- [Overview](#overview)
- [System Architecture](#system-architecture)
- [Repository Structure](#repository-structure)
- [Key Design Blocks](#key-design-blocks)
- [Components Used](#components-used)
- [Simulation](#simulation)
- [Hardware Implementation](#hardware-implementation)
- [Results](#results)
- [Challenges & Future Improvements](#challenges--future-improvements)
- [Applications](#applications)
- [Group Members](#group-members)
- [References](#references)

---

## Overview

This project explores the design, analysis, and hardware implementation of a **Fully Analog PID DC Motor Speed Controller**. A permanent-magnet DC motor fitted with an incremental encoder is driven through a PWM power stage, while the analog control loop continuously compares the target speed against real-time feedback to eliminate error — all without a single line of firmware.

**Control loop summary:**

```
Ref. Speed (Vset) ──► Subtractor (Error) ──► PID Controller ──► PWM Comparator ──► MOSFET Driver ──► DC Motor
                              ▲                                                                        │
                              └──────────────── F-to-V Converter ◄──── Encoder ◄───────────────────────┘
```

## System Architecture

| Stage | Function |
|---|---|
| Subtractor (Error Detection) | Computes `Verror = Vref − Vfb` using a unity-gain differential amplifier |
| PID Controller | Parallel Proportional (inverting amp), Integral (practical integrator), and Derivative (practical differentiator) stages |
| Triangular Wave Generator | Schmitt trigger + integrator produces a ~307 Hz carrier wave |
| PWM Comparator | Compares PID output against the triangular carrier to generate a variable duty-cycle square wave |
| Motor Driver | Low-side N-channel MOSFET switch with flyback diode protection |
| DC Motor + Encoder | JGA25-370 geared motor with integrated quadrature encoder |
| Frequency-to-Voltage Converter | Charge-pump circuit converts encoder pulse frequency into a proportional DC feedback voltage |

## Repository Structure

```
PID controller/
├── .vscode/
├── include/
├── lib/
├── src/
├── test/
├── .gitignore
├── platformio.ini
├── 1.png                   # Breadboard implementation - view 1
├── 2.png                   # Breadboard implementation - view 2
├── fv_cov2.asc             # LTspice netlist for the Frequency-to-Voltage converter
└── README.md               # (this file)
```

> This README lives inside the `PID controller/` folder alongside its images and simulation files. Add further sub-circuit folders (triangular wave generator, PWM comparator, motor driver, subtractor) at the repo root as they're uploaded.

## Key Design Blocks

- **Proportional Stage:** Inverting amplifier, `Kp = R7/R8`, adjustable 0.1 → 10.1
- **Integral Stage:** Practical (lossy) integrator, `Ki` adjustable ≈ 99 → 10,000 s⁻¹
- **Derivative Stage:** Practical differentiator with high-frequency roll-off, `Kd` adjustable 0.1 → 10.1 ms
- **Triangular Wave Generator:** Schmitt trigger + integrator, carrier frequency ≈ 307.13 Hz
- **F-to-V Converter:** Charge-pump topology (C1, D1 1N914, Q1 2N3906) with R1C2 smoothing filter

## Components Used

| Component | Part | Role |
|---|---|---|
| Op-Amp | TL072 / LT1057 / NE5532 | Signal processing (PID, oscillator, F-to-V, subtractor) |
| MOSFET | IRLZ44N | Low-side motor switching |
| PNP Transistor | 2N3906 | Charge-pump switch in F-to-V converter |
| Diode | 1N914 / 1N4007 | Clamping / flyback protection |
| Voltage Regulator | L7805 | Regulated 5 V rail |
| Motor | JGA25-370 (geared, with encoder) | Plant under control |

## Simulation

All circuit blocks were validated in SPICE prior to hardware assembly — see the [`simulation/`](./simulation) folder for the schematic files. The testbench integrates the ±12 V subtraction stage, the three parallel PID gain blocks, the triangular carrier generator, the PWM comparator, the MOSFET switching stage, and the F-to-V feedback network in a single continuous-time simulation.

## Hardware Implementation

The full analog control loop was prototyped on a solderless breadboard, isolating the high-current motor driving path from the sensitive high-impedance PID input stages to minimise noise coupling.

<p align="center">
  <img src="./1.png" alt="Breadboard Implementation - View 1" width="450">
  &nbsp;
  <img src="./2.png" alt="Breadboard Implementation - View 2" width="450">
</p>

*Figure: Breadboard implementation of the fully analog PID DC motor speed controller.*

## Results

| Metric | Measured Value |
|---|---|
| Rise Time (`tr`) | 260 ms |
| Peak Overshoot (`%Mp`) | 29.21% |
| Settling Time (`ts`, 2% criterion) | 860 ms |
| Steady-State Setpoint | 3.56 V |

The system settles to its target speed in under 1 second, demonstrating stable closed-loop control despite the fully analog, discrete implementation.

## Challenges & Future Improvements

**Challenges faced:**
- High-frequency switching noise from the MOSFET stage coupling into the differentiator
- "Derivative kick" from step changes in the reference voltage
- Component tolerance and thermal drift affecting gain accuracy

**Proposed improvements:**
- Anti-windup protection for the integral stage
- Active (Butterworth) filtering in the F-to-V feedback path
- Upgrade to a full H-bridge driver for bidirectional control and regenerative braking

## Applications

- Industrial conveyor synchronisation
- Textile/paper mill tension-controlled winding
- Robotic joint actuation and gimbal stabilisation
- Medical centrifuges and lab mixers requiring jitter-free speed control

## Group Members

| No. | Name | Index Number |
|---|---|---|
| 1 | Piyumal N.P.P | 230493R |
| 2 | Ransara Maldeniya | 230390A |
| 3 | Nayanajith Ranasinghe | 230520B |
| 4 | Peiris E.A.S.S | 230469B |

## References

Full reference list (op-amp/MOSFET/transistor datasheets, control theory and power electronics textbooks) is available in the [project report](./docs/report.pdf).

---

*Department of Electronic and Telecommunication Engineering, Faculty of Engineering, University of Moratuwa.*
