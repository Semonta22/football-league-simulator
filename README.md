# LaLiga Football League Simulator

This is our project for the Modern C++ course. It simulates a football league season many times (Monte Carlo simulation) to estimate the probability of each team winning the league, finishing in the top 4, or getting relegated.

We chose the Spanish league (LaLiga) with 20 teams. The whole project uses only the standard C++ library, so no extra libraries are needed.

## Files in the project

- `CMakeLists.txt`: CMake config to build the project (C++20 and Release mode so it runs faster).
- `types.hpp`: Structs for `Team`, `MatchResult`, `TeamStanding`, and `MonteCarloSummary`.
- `simulation.hpp` / `simulation.cpp`: Logic to simulate one match, one full season, and the Monte Carlo loop.
- `io.hpp` / `io.cpp`: Reads `teams.txt`, prints the final table in the console, and writes `results.csv`.
- `main.cpp`: Main program, handles console arguments and prints execution time.
- `teams.txt`: Sample data with 20 LaLiga teams, their ELO rating, and a home bonus.

## How to build

You need CMake (3.16 or newer) and a C++20 compiler (MinGW on Windows, or GCC/Clang on Linux).

### Windows (PowerShell + MinGW)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

### Linux

```bash
cmake -S . -B build
cmake --build build
```

## How to run

Run the executable from the main project folder (where `teams.txt` is):

```powershell
# Windows
.\build\laliga_sim.exe

# Linux
./build/laliga_sim
```

By default, it reads `teams.txt`, simulates 100000 seasons, prints the summary table, and exports the full 20x20 position probability matrix to `results.csv`.

You can also pass your own arguments in this order:

```text
laliga_sim [teams_file] [num_simulations] [output_csv] [seed]
```

- `teams_file`: path to the CSV file with teams (default: `teams.txt`)
- `num_simulations`: number of seasons to simulate (default: `100000`)
- `output_csv`: name of the output CSV file (default: `results.csv`)
- `seed`: optional positive number to get the exact same results every time (default: random)

Example running 10000 seasons with a fixed seed (`42`):

```powershell
# Windows
.\build\laliga_sim.exe teams.txt 10000 results.csv 42

# Linux
./build/laliga_sim teams.txt 10000 results.csv 42
```

To see the help message:

```powershell
.\build\laliga_sim.exe --help
```

## How the simulation works

- Each team has a base ELO and a `home_bonus`. When a team plays at home, we add the bonus to its ELO.
- From the ELO difference we calculate the expected win probability for each team using the standard ELO formula.
- Each 90-minute match is divided into 6 intervals of 15 minutes. In each interval, both teams have a chance to score based on their expected probability (so 0-0 draws can also happen).
- Every team plays against all the other teams twice (home and away, 38 matches per team).
- The final table is sorted by points (3 for a win, 1 for a draw), then goal difference, and then goals scored.

## Example output (100000 seasons)

```text
Loaded 20 teams from 'teams.txt'.
Running 100000 Monte Carlo season simulations...

=== LaLiga Monte Carlo Simulation (100000 seasons) ===

Rank Team                        ELO   AvgPts    AvgGD   Title%    Top4%   Releg%
---------------------------------------------------------------------------------
1    FC Barcelona               1960    94.46    60.44   54.23%  100.00%    0.00%
2    Real Madrid                1950    93.35    58.58   43.36%   99.99%    0.00%
3    Atletico de Madrid         1860    81.33    39.92    2.40%   98.06%    0.00%
4    Real Betis                 1770    64.82    16.31    0.01%   37.88%    0.00%
5    Villarreal                 1760    62.42    12.99    0.01%   24.64%    0.00%
6    Athletic Club              1750    62.26    12.86    0.00%   23.75%    0.00%
7    Real Sociedad              1730    56.96     5.52    0.00%    7.76%    0.08%
8    Sevilla                    1720    55.00     2.84    0.00%    4.72%    0.19%
9    Celta de Vigo              1700    50.49    -3.32    0.00%    1.32%    0.97%
10   Valencia                   1690    49.01    -5.37    0.00%    0.86%    1.60%
11   Rayo Vallecano             1680    48.03    -6.76    0.00%    0.58%    2.18%
12   Osasuna                    1670    46.07    -9.48    0.00%    0.27%    3.72%
13   Getafe                     1660    43.65   -12.83    0.00%    0.12%    7.14%
14   Espanyol                   1650    40.71   -16.90    0.00%    0.03%   14.35%
15   Deportivo Alaves           1640    39.35   -18.85    0.00%    0.02%   18.92%
16   Deportivo de La Coruna     1630    37.40   -21.57    0.00%    0.01%   27.52%
17   Racing de Santander        1620    35.10   -24.89    0.00%    0.00%   40.41%
18   Levante                    1610    33.28   -27.53    0.00%    0.00%   51.55%
19   Elche                      1600    31.54   -30.09    0.00%    0.00%   62.31%
20   Malaga                     1590    30.39   -31.90    0.00%    0.00%   69.06%
---------------------------------------------------------------------------------

Simulation completed in 5.69 s.
Full 20x20 position probability matrix exported to 'results.csv'.
```