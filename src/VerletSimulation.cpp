#include "VerletSimulation.h"
#include "VerletPhysics.h"
#include "raylib.h"
#include "raymath.h"
#include <cstdlib>

// Generates a non-overlapping random spawn point, then adds a particle.
void VerletSimulation::spawn_particle()
{
    VerletObject obj;
    Vector2 spawn_point = generate_spawn_point(GetScreenWidth() - 40, GetScreenHeight() - 40);
    bool overlap = true;
    while (overlap)
    {
        spawn_point = generate_spawn_point(GetScreenWidth() - 40, GetScreenHeight() - 40);
        overlap = false;
        for (auto& other_obj : verlet_objects_)
        {
            Vector2 to_obj = Vector2Subtract(spawn_point, other_obj.current_position);
            float dist = Vector2Length(to_obj);
            if (dist < (obj.radius + other_obj.radius))
            {
                overlap = true;
                break;
            }
        }
    }
    // Create the particle with its default values.
    obj.acceleration = {0.0, 0.0};
    obj.radius = (float)(rand() % 10 + 5);
    obj.current_position = spawn_point;
    obj.old_position = obj.current_position;
    obj.color = generate_color();
    verlet_objects_.push_back(obj);
    particle_count_++;
}

// Updates every particle and resolves collisions.
void VerletSimulation::update(float dt)
{
    for (auto& obj : verlet_objects_)
    {
        apply_gravity(obj);
        update_position(obj, dt); // Update the particle's position.
        apply_window_constraints(obj);
    }
    solve_collisions(verlet_objects_);
}

// Initializes the window and runs the simulation loop.
void VerletSimulation::run()
{
    SetTargetFPS(120);
    InitWindow(1600, 900, "Verlet Integration");

    // Generate the configured number of initial particles using the same
    // non-overlapping spawn logic as spawn_particle.
    initialize_particles();

    // WindowShouldClose() allows raylib to handle the window-closing sequence.
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            spawn_particle(); // Spawn a particle when Space is pressed.
            // update(GetFrameTime());
        };

        BeginDrawing();

        ClearBackground(BCOLOR); // Clear the background before drawing the next frame.

        // Ten physics substeps per frame improve simulation accuracy.
        // More substeps increase accuracy but reduce speed.
        for (int i = 0; i < 10; i++)
        {
            update(GetFrameTime() / 10);
        }

        DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 20, ACOLOR);
        DrawText(TextFormat("Particles: %i", particle_count_), 10, 30, 20, ACOLOR);

        for (auto& obj : verlet_objects_)
        {
            draw_object(obj);
        }

        EndDrawing();

        if (GetFPS() > 60)
        {
            spawn_particle();
        }
    }

    CloseWindow();
}

// Generates the configured number of initial particles.
void VerletSimulation::initialize_particles()
{
    for (int i = 0; i < particle_count_; i++)
    {
        VerletObject obj;
        Vector2 spawn_point = generate_spawn_point(GetScreenWidth() - 40, GetScreenHeight() - 40);
        bool overlap = true;
        while (overlap)
        {
            spawn_point = generate_spawn_point(GetScreenWidth() - 40, GetScreenHeight() - 40);
            overlap = false;
            for (auto& other_obj : verlet_objects_)
            {
                Vector2 to_obj = Vector2Subtract(spawn_point, other_obj.current_position);
                float dist = Vector2Length(to_obj);
                if (dist < (obj.radius + other_obj.radius))
                {
                    overlap = true;
                    break;
                }
            }
        }
        obj.acceleration = {0.0, 0.0};
        obj.radius = (float)(rand() % 10 + 5);
        obj.current_position = spawn_point;
        obj.old_position = obj.current_position;
        obj.color = generate_color();
        verlet_objects_.push_back(obj);
    }
}
