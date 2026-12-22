# 12 V to 5 V / 3.3 V Dual-Output Buck Converter

A small two-layer PCB that converts a 12 V input into two regulated outputs, 5 V and 3.3 V, at up to 0.5 A each. It uses two TPS54202 synchronous buck regulators and was designed in KiCad 9 as an EPD course project.

![3D view of the board](dual_buck_3d.png)

> **Status:** the design passes KiCad's ERC and DRC with 0 errors and has been simulated in LTspice. The board has not been built or bench-tested yet.

## Contents

- [Why this design](#why-this-design)
- [Specifications](#specifications)
- [Schematic](#schematic)
- [How it works](#how-it-works)
- [Component selection](#component-selection)
- [Efficiency](#efficiency)
- [Simulation results](#simulation-results)
- [PCB](#pcb)
- [Project files](#project-files)
- [Limitations and next steps](#limitations-and-next-steps)

## Why this design

Many projects have a 12 V supply but need 5 V for modules and sensors and 3.3 V for microcontrollers. The simplest solution is a linear regulator for each output, but a linear regulator burns the extra voltage as heat. A buck converter switches the input on and off and uses an inductor to step the voltage down, so much less energy is wasted.

| At 5 V / 0.5 A and 3.3 V / 0.5 A | Two linear regulators | This board |
|---|---|---|
| Output power | 4.16 W | 4.16 W |
| Input current from 12 V | 1.0 A | about 0.38 A (estimated) |
| Input power | 12 W | about 4.6 W (estimated) |
| Wasted as heat | **7.8 W** | **about 0.4 W** (estimated) |
| Efficiency | **35%** | **about 90%** (estimated) |
| Heatsink | needed | not expected to be needed |

Other advantages:

- **Independent outputs:** each output has its own regulator, so the 3.3 V output does not depend on the 5 V one.
- **Synchronous switching:** a MOSFET inside the chip replaces the usual freewheeling diode, which lowers the losses.
- **Protected input:** a fuse, reverse-polarity protection and a voltage-spike clamp.
- **Easy to test:** labelled test points for the supply rails, EN and GND, with screw terminals for wiring.

The trade-offs are more components, a more careful PCB layout, and some switching ripple and noise that a linear regulator does not have.

## Specifications

| Parameter | Value |
|---|---|
| Input | 12 V nominal (simulated from 10 V to 14 V) |
| Output 1 (J2) | 5 V, 0.5 A |
| Output 2 (J3) | 3.3 V, 0.5 A |
| Switching frequency | 500 kHz |
| Input protection | 1 A fuse, reverse-polarity diode, TVS diode |
| Board size | 52.1 mm × 29 mm, 2 layers, 1.6 mm thick |
| Revision | 1.2 |

## Schematic

![Schematic diagram](schematic.png)

A sharper version is in [schematic.pdf](schematic.pdf).

> **Note:** the UVLO text on the schematic (start 9.4 V, stop 8.8 V) counts the EN pin current of only one regulator. With both connected, the values at the +12V rail are about 9.2 V and 8.1 V.

## How it works

```mermaid
flowchart LR
    J1["J1: 12 V input"] --> F1["F1: fuse"] --> D1["D1: reverse protection"] --> R["+12V rail<br/>D2 clamp, C13 bulk"]
    R --> U1["U1: TPS54202"] --> L1["L1 and output capacitors"] --> J2["J2: 5 V, 0.5 A"]
    R --> U2["U2: TPS54202"] --> L2["L2 and output capacitors"] --> J3["J3: 3.3 V, 0.5 A"]
```

### 1. Input protection

- **F1 (1 A slow-blow fuse)** disconnects the board if it draws too much current.
- **D1 (SS34 Schottky diode)** blocks current if + and − are swapped.
- **D2 (SMBJ15A TVS diode)** clamps voltage spikes.
- **C13 (100 µF)** reduces the surge when the supply is plugged in.

### 2. Undervoltage lockout (UVLO)

R5 and R6 divide the input voltage and drive the EN pin of both regulators. The outputs therefore turn on and off together, and stay off when the input is too low. The gap between the start and stop voltages prevents rapid on/off switching near the limit.

### 3. Buck conversion

Each TPS54202 contains two MOSFETs that switch 500,000 times a second:

1. **High-side MOSFET on:** the inductor connects to the input, and its current rises.
2. **Low-side MOSFET on:** the inductor keeps supplying the load, and its current falls.
3. **Output capacitors** smooth this into a steady DC voltage.

The share of time the high-side MOSFET is on (the duty cycle) sets the output. Ideally `D = Vout / Vin`, where Vin is about 11.6 V after the fuse and D1:

| Channel | Duty cycle | Inductor ripple current |
|---|---|---|
| 5 V | about 43% | about 0.17 A peak to peak |
| 3.3 V | about 28% | about 0.14 A peak to peak |

Ripple current is `Vout × (1 − D) / (L × f)`.

### 4. Feedback

The regulator adjusts the duty cycle to keep its FB pin at 0.596 V, so two resistors set each output voltage:

```
Vout = 0.596 V × (1 + Rtop / Rbottom)

CH1: 0.596 × (1 + 102k / 13.7k) = 5.03 V
CH2: 0.596 × (1 + 100k / 22.1k) = 3.29 V
```

C6 and C12 are feed-forward capacitors, included to improve loop stability.

## Component selection

| Part | Value | Why |
|---|---|---|
| U1, U2 | TPS54202 | 4.5–28 V input, 2 A rating (well above 0.5 A), built-in MOSFETs and 5 ms soft-start |
| L1, L2 | 33 µH | Keeps ripple current low; 2.5 A saturation rating is far above the 0.59 A simulated peak |
| C4, C5, C10, C11 | 22 µF | Two per output, for low voltage ripple |
| C1, C7 | 10 µF | Supply the switching current close to each regulator |
| C2, C8 | 100 nF | Filter high-frequency noise at each VIN pin |
| C3, C9 | 100 nF | Bootstrap capacitors that power the high-side MOSFET driver |
| R1–R4 | see schematic | Set the output voltages |
| R5, R6 | 316 kΩ, 45.3 kΩ | Set the UVLO start and stop voltages |

## Efficiency

Efficiency is output power divided by input power. **The board has not been measured**, so these figures come from simulation and the datasheet.

| Source | Efficiency | What it includes |
|---|---|---|
| LTspice simulation, whole board | 94% | Conduction losses only, so it is optimistic |
| TI datasheet curve, 12 V to 5 V at 0.5 A | about 95% | Regulator circuit only, read from the graph |
| TI datasheet curve, 12 V to 3.3 V at 0.5 A | about 93% | Regulator circuit only, read from the graph |
| **Estimate for this board at full load** | **about 90%** | Datasheet curves plus the fuse and D1 losses |

**How the estimate is calculated**

```
5 V channel:     2.52 W / 0.95 = 2.65 W
3.3 V channel:   1.65 W / 0.93 = 1.77 W
Power at the +12V rail         = 4.42 W
Fuse and D1 (12 V → 11.58 V)   : 4.42 W × 12 / 11.58 = 4.58 W
Efficiency                     = 4.16 W / 4.58 W ≈ 91%, rounded to about 90%
```

**Where the power goes**

- **D1 and the fuse:** about 0.16 W, the price of reverse-polarity protection. It is the largest single loss in the simulation.
- **Inductor and MOSFET resistance:** about 0.06 W per channel.
- **Switching and gate-drive losses:** not simulated, but included in TI's curves.

**Compared with a linear regulator,** where the best possible efficiency is `Vout / Vin`:

| Output | Linear regulator | Buck regulator (TI curve) |
|---|---|---|
| 5 V | 42% | about 95% |
| 3.3 V | 27% | about 93% |

At very light loads the chip skips pulses to save power, but efficiency still drops. TI's curves show roughly 85% at 10 mA.

## Simulation results

Simulated in LTspice 24 with a 12 V input and 0.5 A on each output, unless noted.

| Check | Design | Simulated |
|---|---|---|
| 5 V output | 5.03 V | 5.033 V |
| 3.3 V output | 3.29 V | 3.292 V |
| Output ripple | – | about 1 mV |
| Input current | under 1 A | 0.37 A |
| Peak inductor current (L1 / L2) | under 2.5 A | 0.59 A / 0.57 A |
| Load step, 0.1 A to 0.5 A and back | – | within about ±50 mV |
| Output change, 10–14 V input and 0.01–0.5 A load | – | under 1 mV |
| Start / stop voltage at J1 | – | 9.4 V / 8.5 V |
| Reversed input | blocked | outputs stay at 0 V |

![LTspice start-up waveforms](simulation/simulation%20graph.jpeg)

Both outputs settle after a soft-start of about 5 ms.

**Limits of the simulation:** the TPS54202 model is a simplified one based on typical datasheet values, not TI's official model. Heat, PCB layout effects, short circuits and real efficiency are not covered, and the load-step result is only indicative.

### Run the simulation

1. Install [LTspice](https://www.analog.com/en/resources/design-tools-and-calculators/ltspice-simulator.html).
2. Open one of the `.cir` files from the `simulation` folder and click **Run**.
3. Click the graph window, press **Ctrl+A**, and add `V(in) V(v5) V(v33)`.
4. Press **Ctrl+L** to see the measured values.

| File | Test |
|---|---|
| `test1_normal.cir` | Start-up and steady state at full load |
| `test2_sweep.cir` | Different input voltages and loads |
| `test3_uvlo.cir` | Start and stop voltages |
| `test4_loadstep.cir` | Load jumps between 0.1 A and 0.5 A |
| `test5_reverse.cir` | Input + and − swapped |

Keep `board.inc` and `tps54202.lib` in the same folder, because every test uses them.

## PCB

- Two copper layers, with a ground plane on the back
- 52.1 mm × 29 mm, with four M3 mounting legs
- Surface-mount parts, with screw terminals for input and outputs
- DRC: 0 errors and no unconnected nets

| Top | Back |
|---|---|
| ![Top side](dual_buck_front.png) | ![Back side](dual_buck_back.png) |

## Project files

| File | Description |
|---|---|
| `dual_buck.kicad_pro` | KiCad project (open this first) |
| `dual_buck.kicad_sch` | Schematic |
| `dual_buck.kicad_pcb` | PCB layout |
| `schematic.pdf`, `schematic.png` | Schematic as a PDF and an image |
| `PAVAN_23f3100013_BOM.xlsx` | Bill of materials with DigiKey India prices |
| `PROJECT_MEMORY.md` | Version history, decisions, known issues and to-do list |
| `gerbers/` | Manufacturing files |
| `simulation/` | LTspice tests |
| `m3_leg_10mm.wrl` | 3D model of the mounting legs |

## Limitations and next steps

- Build the board and measure output voltage, ripple, efficiency and temperature.
- The 1 A fuse limits the total output power, even though each regulator is rated for 2 A.
- Replacing D1 with a P-channel MOSFET would keep the reverse protection and reduce its loss.
- Resistor and reference tolerances mean a real board could read 4.82–5.25 V and 3.16–3.43 V.

## References

- [TPS54202 datasheet, Texas Instruments (SLVSD26C)](https://www.ti.com/lit/ds/symlink/tps54202.pdf)

## Author

Pavan
