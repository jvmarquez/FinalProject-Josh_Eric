# Classical Circuit Calculator

EECE 2140 final project by Eric Sebastian and Joshua Marquez. Eric Sebastian is the project lead.

## Build and run

Open a terminal in the repository folder. Install `g++` with C++17 support and make sure it is available on your terminal’s `PATH`.

### VS Code with WSL, Linux, or Git Bash

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o build/calculator
./build/calculator
```

### Windows PowerShell

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/tasks.cpp src/calculator.cpp -o build/calculator.exe
.\build\calculator.exe
```

## Usage

| Option | Calculation |
|---|---|
| 1 | Resistance, R = V / I |
| 2 | Current, I = V / R |
| 3 | Power, P = V × I |
| 4 | Series resistance |
| 5 | Parallel resistance |
| 6 | Oscilloscope waveform simulator |
| 0 | Exit |

Enter one number per prompt. Use volts, amperes, and ohms. For example, option 1 with 12 V and 2 A returns `6.0000 ohms`. Option 5 with two 100-ohm resistors returns `50.0000 ohms`.

The calculator uses nonnegative values for basic DC circuits. Division denominators and individual resistor values must be positive. Enter 1–100 resistors for series and parallel calculations. DC results display to four decimal places.

### Oscilloscope

Choose option 6, then select sine, square, or triangle. Enter a positive frequency in hertz and a nonnegative peak amplitude in volts, measured from zero to the positive peak. The simulator displays frequency, period, peak-to-peak voltage, RMS voltage, and minimum, maximum, and average voltage. The waveforms have zero DC offset, and the square wave uses a 50% duty cycle.

For example, a 1,000 Hz sine wave with a 2 V peak has a 0.001 s period, 4 V peak-to-peak, and about 1.41421 V RMS.

## Validate and reproduce results

Build the calculator using the Bash instructions above, then run these commands from the repository root. Each command replays a saved scenario. The output column shows the measurement lines to compare against the hand calculations.

| Scenario | Hand calculation | Expected program output | Command (Bash) |
|---|---|---|---|
| Resistance at 12 V and 2 A | R = 12 / 2 = 6 Ω | `Resistance = 6.0000 ohms` | `./build/calculator < tests/01.in` |
| Parallel resistors of 1 Ω, 2 Ω, and 4 Ω | R = 1 / (1/1 + 1/2 + 1/4) = 4/7 Ω | `Parallel resistance = 0.5714 ohms` | `./build/calculator < tests/17.in` |
| Sine wave at 1,000 Hz with a 2 V peak | T = 1/1000 = 0.001 s, Vpp = 2 × 2 = 4 V, and Vrms = 2/√2 ≈ 1.41421 V | `Period = 0.001 s`, `Peak-to-peak voltage = 4 V`, and `RMS voltage = 1.41421 V` | `./build/calculator < tests/oscilloscope.in` |

The oscilloscope scenario also runs square and triangle waves. See [its saved expected readings](tests/oscilloscope.expected) for the full set of measurements checked by the test runner.

## Project files

- `src/main.cpp` runs the repeating switch menu.
- `src/tasks.h` and `src/tasks.cpp` handle prompts and run one task per calculation.
- `src/calculator.h` and `src/calculator.cpp` define the `CircuitCalculator` class and its formulas.
- `tests/` contains saved inputs and expected outputs. `test.sh` builds the program and checks its output.
- `docs/` contains project planning workbooks and iteration reports.

Eric is responsible for resistance, current, and series resistance. Joshua is responsible for power, parallel resistance, and the menu.

## Tests

Run from the repository root in WSL, Linux, or Git Bash with `g++`, `grep`, `mkdir`, `dirname`, and `basename` available:

```bash
bash test.sh
```

The script builds the calculator, runs all 19 saved scenarios, and reports the pass and fail counts. The scenarios cover normal calculations, invalid input, and boundary cases such as zero waveform amplitude.
