# Verlet Integration - using Raylib

Currently has no optimization, will be optimized in future.

To compile and run the simulation, use in the project directory itself. No need to cd into `src`

```shell
xmake build
xmake run
```

## Source layout

- `src/main.cpp` starts the simulation.
- `src/VerletSimulation.h` and `src/VerletSimulation.cpp` own the simulation state and window loop.
- `src/VerletObject.h` defines a particle, while `src/SimulationConfig.h` holds shared display and particle constants.
- `src/VerletPhysics.h` and `src/VerletPhysics.cpp` contain the particle physics and drawing helpers.

Note: `Raylib` is developed by raysan5. check [Raylib](https://github.com/raysan5/raylib) on github
