# LaLiga Monte Carlo Football Simulator

A Modern C++ (C++20) command-line application that runs Monte Carlo simulations of a full football league season using ELO ratings and home-field advantage. Built with the C++ Standard Library only (no third-party dependencies).

## Features

- Loads custom league datasets from CSV (`name,elo,home_bonus`), including a ready-to-use 20-team LaLiga sample dataset (`teams.txt`).
- Simulates double round-robin seasons (38 matches per team for a 20-team league).
- Models match scoring across six 15-minute intervals based on ELO win expectancy and home advantage, naturally allowing realistic scorelines including `0-0`.
- Runs configurable Monte Carlo simulations (default: `100,000` seasons) to compute average points, average goal difference, title probability, Top 4 probability, and relegation probability (bottom 3).
- Exports the full $N \times N$ finishing-position probability matrix and summary metrics to a CSV file (`results.csv`).

## Project Structure

- `CMakeLists.txt` — CMake build configuration (C++20, Release optimization by default).
- `types.hpp` — Core data structures (`Team`, `MatchResult`, `TeamStanding`, `MonteCarloSummary`).
- `simulation.hpp` / `simulation.cpp` — ELO probability model, match simulation, full season engine, and Monte Carlo aggregator.
- `io.hpp` / `io.cpp` — CSV input parser, formatted console summary table, and $N \times N$ CSV matrix exporter.
- `main.cpp` — CLI entry point, argument parsing, RNG seeding, and execution timer.
- `teams.txt` — Sample LaLiga dataset with 20 teams.

## Prerequisites

- CMake `>= 3.16`
- A C++20-compatible compiler:
  - **Windows:** MinGW-w64 (`g++` and `mingw32-make`, e.g. via WinLibs)
  - **Linux:** GCC (`g++`) or Clang (`clang++`) with `make`

## Build Instructions

### Windows (PowerShell + MinGW)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

### Linux (Bash)

```bash
cmake -S . -B build
cmake --build build
```

## Usage

Run the executable from the project root directory (where `teams.txt` is located):

```text
laliga_sim [teams_file] [num_simulations] [output_csv] [seed]
```

| Argument | Description | Default |
| --- | --- | --- |
| `teams_file` | Path to the input CSV file (`name,elo,home_bonus`) | `teams.txt` |
| `num_simulations` | Number of full seasons to simulate | `100000` |
| `output_csv` | Output path for the $N \times N$ probability matrix CSV | `results.csv` |
| `seed` | Optional non-negative integer seed for reproducible runs | Random (`std::random_device`) |

### Examples

Run with default settings (100,000 seasons using `teams.txt`):

```powershell
# Windows
.\build\laliga_sim.exe

# Linux
./build/laliga_sim
```

Run 10,000 seasons with a fixed seed (`42`) for reproducible results:

```powershell
# Windows
.\build\laliga_sim.exe teams.txt 10000 results.csv 42

# Linux
./build/laliga_sim teams.txt 10000 results.csv 42
```

Display help message:

```powershell
.\build\laliga_sim.exe --help
```

## Simulation Model Overview

1. **Effective ELO & Win Expectancy:** For each match, the home team receives its `home_bonus` added to its base ELO. Expected win probability is computed as:
   `P_home = 1 / (1 + 10^((elo_away - effective_elo_home) / 400))`
2. **Goal Generation:** Each 90-minute match is divided into 6 independent 15-minute intervals. Per-interval goal probability is scaled from a base rate (`0.22`) by `2 * P_expected` and clamped to `[0.02, 0.65]`.
3. **Standings & Tiebreakers:** Teams earn 3 points for a win, 1 for a draw, and 0 for a loss. Final table rankings are sorted by points, then goal difference, then goals scored.

## Sample Output (100,000 Seasons)

```text
Loaded 20 teams from 'teams.txt'.
Running 100000 Monte Carlo season simulations...

=== LaLiga Monte Carlo Simulation (100000 seasons) ===

Rank Team                        ELO   AvgPts    AvgGD   Title%    Top4%   Releg%
---------------------------------------------------------------------------------
1    FC Barcelona               1960    94.47    60.44   54.30%  100.00%    0.00%
2    Real Madrid                1950    93.29    58.50   43.42%   99.98%    0.00%
3    Atletico de Madrid         1860    81.33    39.94    2.28%   98.10%    0.00%
4    Real Betis                 1770    64.80    16.26    0.01%   37.75%    0.00%
5    Villarreal                 1760    62.38    12.93    0.00%   24.35%    0.01%
6    Athletic Club              1750    62.29    12.89    0.00%   24.05%    0.01%
7    Real Sociedad              1730    56.95     5.54    0.00%    7.78%    0.07%
8    Sevilla                    1720    55.02     2.86    0.00%    4.76%    0.19%
9    Celta de Vigo              1700    50.50    -3.34    0.00%    1.32%    0.98%
10   Valencia                   1690    49.05    -5.33    0.00%    0.87%    1.51%
11   Rayo Vallecano             1680    48.09    -6.69    0.00%    0.62%    2.06%
12   Osasuna                    1670    46.11    -9.42    0.00%    0.27%    3.68%
13   Getafe                     1660    43.63   -12.85    0.00%    0.09%    7.14%
14   Espanyol                   1650    40.69   -16.94    0.00%    0.04%   14.48%
15   Deportivo Alaves           1640    39.36   -18.82    0.00%    0.01%   19.03%
16   Deportivo de La Coruna     1630    37.44   -21.55    0.00%    0.01%   27.48%
17   Racing de Santander        1620    35.08   -24.90    0.00%    0.00%   40.38%
18   Levante                    1610    33.29   -27.52    0.00%    0.00%   51.48%
19   Elche                      1600    31.57   -30.03    0.00%    0.00%   62.04%
20   Malaga                     1590    30.32   -31.95    0.00%    0.00%   69.45%
---------------------------------------------------------------------------------

Simulation completed in 5.67 s.
Full 20x20 position probability matrix exported to 'results.csv'.
```