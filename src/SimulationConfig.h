#pragma once

#include "raylib.h"

// Define colors as {r, g, b, a} values using two-digit hexadecimal components.
#define ACOLOR {0x88, 0xFF, 0x77, 0xBB}      // Accent color with a greenish tint
#define BCOLOR {0x11, 0x11, 0x11, 0xFF}      // Background color
#define FCOLOR RAYWHITE                      // Foreground color: raylib's slightly gray white
#define WATER_COLOR {0x4D, 0xC3, 0xFF, 0xFF} // Water color with a semi-transparent blue tint
#define PARTICLE_RADIUS 5                    // Particle radius

extern bool is_circular_constraint_enabled_; // Flag to enable/disable circular constraint
extern bool is_random_radius_enabled_;       // Flag to enable/disable random radius generation
extern bool is_random_color_enabled_;        // Flag to enable/disable random color generation
