# HPC Disease Simulation

Event-driven C++ simulation of disease transmission across populations, built during the HPC Programming Lab (HPC-05) at Deggendorf Institute of Technology.

It models susceptible, infected, recovered and vaccinated people across multiple populations, with configurable vaccination rates, transmissibility and infectious duration. Parameters come from an `.ini` file, results are written to CSV, and the project ships with a Dockerfile and example configs for single-population, multi-population and deterministic runs.

## What it does

- Simulates infection spread, recovery and vaccination over time
- Supports several populations with different sizes and vaccination rates
- Reads disease and population parameters from `disease_in.ini`
- Writes per-population details and statistics to CSV (`disease_details.csv`, `disease_stats.csv`)
- Includes a small test file (`simulation/test.cpp`, using doctest)

## Build and run

```bash
g++ -std=c++17 -Iinclude simulation/main.cpp simulation/simulation.cpp -o disease_sim
./disease_sim
```

Or with Docker:

```bash
docker build -t disease-sim .
docker run disease-sim
```

Try the examples in `examples/` — copy one of the `disease_in.ini` files to the project root and run.

## Origin

This started from the HPC-05 Programming Lab course template at DIT and was developed further as a learning project. The simulation code in `simulation/` is my own work; `include/` holds the third-party headers it depends on (INIReader, doctest).

## Tech

C++17 · Docker · INIReader · doctest
