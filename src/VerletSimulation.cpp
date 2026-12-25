#include "VerletSimulation.h"
#include "VerletPhysics.h"
#include "raylib.h"
#include "raymath.h"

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
        for (auto &other_obj : verlet_objects_)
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
    obj.radius = generate_radius();
    obj.current_position = spawn_point;
    obj.old_position = obj.current_position;
    obj.color = generate_color();
    verlet_objects_.push_back(obj);
    particle_count_++;
}

// Updates every particle and resolves collisions.
void VerletSimulation::update(float dt)
{
    for (auto &obj : verlet_objects_)
    {
        apply_gravity(obj);
        update_position(obj, dt); // Update the particle's position.
        if (is_circular_constraint_enabled_)
        {
            apply_circular_constraint(obj); // Apply circular constraint if enabled.
        }
        else
        {
            apply_window_constraints(obj); // Apply window constraints if circular constraint is disabled.
        }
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

    double physics_ms = 0.0;

    // WindowShouldClose() allows raylib to handle the window-closing sequence.
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            spawn_particle(); // Spawn a particle when Space is pressed.
            // update(GetFrameTime());
        }
        else if (IsKeyDown(KEY_RIGHT))
        {
            spawn_particle();
        }
        else if (IsKeyDown(KEY_LEFT))
        {
            if (!verlet_objects_.empty())
            {
                verlet_objects_.pop_back(); // Remove the last particle when Left Arrow is pressed.
                particle_count_--;
            }
        }
        // apply a circular force tangential to the circular constraint centre, to the last added particle only if circular constraint is enabled, with enough force power to make the entire simulation move when opposing the particle.
        else if (IsKeyDown(KEY_UP))
        {
            if (is_circular_constraint_enabled_ && !verlet_objects_.empty())
            {
                VerletObject &last_obj = verlet_objects_.back();
                const Vector2 position = {800, 450}; // Circular constraint's center
                const Vector2 to_obj = Vector2Subtract(last_obj.current_position, position);
                const float dist = Vector2Length(to_obj);
                if (dist < 400.0f) // Only apply force if the particle is within the circular constraint
                {
                    const Vector2 n = Vector2Normalize(to_obj);
                    const Vector2 tangential_force = {-n.y * 1000000.0f, n.x * 1000000.0f}; // Tangential force vector
                    accelerate(last_obj, tangential_force);                                 // Apply the tangential force to the last particle
                }
            }
        }

        BeginDrawing();

        ClearBackground(BCOLOR); // Clear the background before drawing the next frame.

        // Ten physics substeps per frame improve simulation accuracy.
        // More substeps increase accuracy but reduce speed.
        // for (int i = 0; i < 10; i++)
        // {
        //     update(GetFrameTime() / 10);
        // }

        const double start_time = GetTime();
        const float substep_dt = GetFrameTime() / 10.0f;
        for (int i = 0; i < 10; i++)
        {
            update(substep_dt);
        }
        physics_ms = (GetTime() - start_time) * 1000.0; // Calculate the time taken for physics updates in milliseconds.

        DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 20, ACOLOR);
        DrawText(TextFormat("Particles: %i", particle_count_), 10, 30, 20, ACOLOR);
        if (is_circular_constraint_enabled_)
        {
            DrawText(TextFormat("Tangential Force Applied?: %s", IsKeyDown(KEY_UP) ? "Yes" : "No"), 10, 50, 20, ACOLOR);
        }
        DrawText(TextFormat("Physics Time: %.2f ms", physics_ms), 10, 70, 20, ACOLOR);

        if (is_circular_constraint_enabled_)
        {
            DrawCircleLines(800, 450, 400, ColorFromHSV(0.0, 0.0, 0.2)); // Draw the circular constraint
        }

        for (auto &obj : verlet_objects_)
        {
            draw_object(obj);
        }

        EndDrawing();

        if (particle_count_ < 2500)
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
            for (auto &other_obj : verlet_objects_)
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
        obj.radius = generate_radius();
        obj.current_position = spawn_point;
        obj.old_position = obj.current_position;
        obj.color = generate_color();
        verlet_objects_.push_back(obj);
    }
}
