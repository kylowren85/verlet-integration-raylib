#pragma once

#include "SimulationConfig.h"

// A VerletObject represents a particle in the simulation.
struct VerletObject
{
    Vector2 current_position;
    Vector2 old_position;
    Vector2 acceleration;
    float radius = PARTICLE_RADIUS;
    Color color = FCOLOR;
};
