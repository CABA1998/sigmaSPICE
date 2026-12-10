# sigmaSPICE

An educational SPICE-style circuit simulator written in modern C++ (C++17).

The engine turns a circuit's topology into a system of equations using
**Modified Nodal Analysis (MNA)**, solves for node voltages and branch currents,
and is meant to show *where every equation comes from*. The long-term goal is a
path from DC analysis to transient simulation and statistical (Monte Carlo /
process-variation) analysis, with a web front end.

## Roadmap

### Phase 1: first solved circuit (DC, terminal)

| Milestone | What | Done when |
|---|---|---|
| **M1. Circuit model** | `Resistor`, `VoltageSource`, `Circuit` (composition) | A test builds the 9 V / 1 kΩ / 2 kΩ divider and prints its netlist |
| **M2. MNA assembly** | Each element *stamps* its contribution into `A x = b` | The assembled matrix matches the hand-derived one entry by entry |
| **M3. Solver + report** | Gaussian elimination with partial pivoting, branch currents | V(2) = 6 V and I = 3 mA in both resistors; a parallel branch is solved without changing the solver |

Reference circuit:

```
 (1) ──[ R1 = 1 kΩ ]── (2) ──[ R2 = 2 kΩ ]── (0) GND
  │                                           │
  └────────────── [ V1 = 9 V ] ───────────────┘
```

### Later

- Equation explorer: trace each matrix row back to the component that produced it.
- Capacitors and transient analysis (backward Euler companion models).
- Nonlinear devices and Newton-Raphson.
- Sparse matrices and larger circuits.
- Monte Carlo and process-variation analysis (statistical yield).
- WebAssembly build (Emscripten) and a visual schematic editor for the web.
- Hand-drawn schematic recognition.

## Build and test

Requires CMake ≥ 3.16 and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/sigmaspice
```

## About

A learning project: the engine is built step by step, one class and one
function at a time.
