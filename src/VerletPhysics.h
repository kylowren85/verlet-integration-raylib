#pragma once

#include "VerletObject.h"
#include <vector>

// Generates a random radius for particles, with an optional additional factor.
float generate_radius(float more_factor = 5.0f);

// Generates a random particle spawn point within the window boundaries.
Vector2 generate_spawn_point(int x_limit, int y_limit);

// Generates a bright pastel color with low saturation.
Color generate_color();

// Updates a particle's position using Verlet integration.
void update_position(VerletObject &obj, float dt);

// Accelerates a particle by the given acceleration vector.
void accelerate(VerletObject &obj, Vector2 acc);

// Draws a particle using its position, radius, and color.
void draw_object(const VerletObject &obj);

// Applies gravity to a particle using the accelerate function.
void apply_gravity(VerletObject &obj);

// Constrains particles to a circle, like particles inside a cross-sectioned can.
void apply_circular_constraint(VerletObject &obj);

// Constrains a particle to remain inside the window.
void apply_window_constraints(VerletObject &obj);

// Resolves particle collisions with a grid based spatial partitioning algorithm.
// Overlapping particles are moved apart along the axis between their centers.
void solve_collisions(std::vector<VerletObject> &verlet_objects);
