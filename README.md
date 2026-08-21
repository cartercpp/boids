# Boids

A from-scratch Boids flocking simulation written in modern C++.

Implements the classic three rules of flocking behavior and renders the result live in the Windows console.

## Features

- Separation, Alignment, and Cohesion
- Custom 2D vector class
- Real-time terminal visualization
- Screen wrapping

## Rules

- **Separation** — steer away from nearby boids
- **Alignment** — match velocity with nearby boids
- **Cohesion** — move toward the average position of nearby boids

## Build

Open `BoidsFromScratch.sln` in Visual Studio, or compile manually:

```bash
g++ -std=c++20 BoidsFromScratch/main.cpp -o boids
```

Note: Uses Windows console APIs (`Windows.h`).

## Run

```bash
./boids
```

Press **Enter** to stop.
