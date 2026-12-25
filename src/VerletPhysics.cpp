#include "VerletPhysics.h"
#include "raymath.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <unordered_map>

// Global flags for simulation configuration. Referenced in SimulationConfig.h and VerletSimulation.h.
bool is_circular_constraint_enabled_ = false;
bool is_random_radius_enabled_ = true;
bool is_random_color_enabled_ = true;

const Vector2 gravity = {0.0, 981.0};

float generate_radius(float more_factor)
{
    if (is_random_radius_enabled_)
    {
        return (float)(rand() % PARTICLE_RADIUS + more_factor); // Generate a random radius within the specified range.
    }
    else
    {
        return PARTICLE_RADIUS; // Return the default particle radius if random radius generation is disabled.
    }
}

Vector2 generate_spawn_point(int x_limit, int y_limit)
{
    // srand(time(NULL));
    Vector2 spawn_point = {(float)(rand() % x_limit), (float)(rand() % y_limit)};
    spawn_point.x += 20;
    spawn_point.y += 20;
    return spawn_point;
}

Color generate_color()
{
    if (is_random_color_enabled_)
    {
        Color color = ColorFromHSV((float)(rand() % 360), 0.3, 1.0);
        return color;
    }
    else
    {
        return WATER_COLOR; // Return the default foreground color if random color generation is disabled.
    }
}

void update_position(VerletObject &obj, float dt)
{
    const Vector2 velocity = obj.current_position - obj.old_position;
    obj.old_position = obj.current_position;
    obj.current_position += Vector2Add(velocity, Vector2Scale(obj.acceleration, dt * dt)); // Verlet equation
    obj.acceleration = {0.0, 0.0};                                                         // Acceleration is set to the correct value every frame.
}

void accelerate(VerletObject &obj, Vector2 acc)
{
    obj.acceleration += acc;
}

void draw_object(const VerletObject &obj)
{
    DrawCircleV(obj.current_position, obj.radius, obj.color);
}

void apply_gravity(VerletObject &obj)
{
    accelerate(obj, gravity);
}

void apply_circular_constraint(VerletObject &obj)
{
    const Vector2 position = {800, 450}; // Circular constraint's center
    const float radius = 400.0;          // Circle radius
    const Vector2 to_obj = Vector2Subtract(obj.current_position, position);
    const float dist = Vector2Length(to_obj);
    if (dist > (radius - obj.radius))
    {
        const Vector2 n = Vector2Normalize(to_obj);
        obj.current_position = Vector2Add(position, Vector2Scale(n, radius - obj.radius));
    }
}

void apply_window_constraints(VerletObject &obj)
{
    const int screen_width = GetScreenWidth();
    const int screen_height = GetScreenHeight();
    const Vector2 position = obj.current_position;

    if (position.x - obj.radius < 0)
    {
        obj.current_position.x = obj.radius;
    }
    else if (position.x + obj.radius > screen_width)
    {
        obj.current_position.x = screen_width - obj.radius;
    }

    if (position.y - obj.radius < 0)
    {
        obj.current_position.y = obj.radius;
    }
    else if (position.y + obj.radius > screen_height)
    {
        obj.current_position.y = screen_height - obj.radius;
    }
}

namespace
{
    struct Cell
    {
        int x;
        int y;
        bool operator==(const Cell &other) const
        {
            return x == other.x && y == other.y;
        }
    };
    struct CellHash
    {
        size_t operator()(const Cell &cell) const
        {
            const size_t hash_x = std::hash<int>()(cell.x);
            const size_t hash_y = std::hash<int>()(cell.y);
            return hash_x ^ (hash_y + static_cast<size_t>(0x9e3779b9) + (hash_x << 6) + (hash_x >> 2));
        }
    };
    Cell get_cell(Vector2 position, float cell_size)
    {
        return {static_cast<int>(position.x / cell_size), static_cast<int>(position.y / cell_size)};
    };

    void resolve_collision(
        VerletObject &a,
        VerletObject &b,
        size_t index_a,
        size_t index_b)
    {
        const float dx = a.current_position.x - b.current_position.x;
        const float dy = a.current_position.y - b.current_position.y;
        const float minimum_distance = a.radius + b.radius;
        const float distance_squared = dx * dx + dy * dy;

        if (distance_squared >= minimum_distance * minimum_distance)
        {
            return;
        }
        Vector2 normal;
        float distance = 0.0f;

        if (distance_squared > 0.00000001f)
        {
            distance = std::sqrt(distance_squared);
            normal = {dx / distance, dy / distance};
        }
        else
        {
            // Pick a deterministic direction when both centers are identical.
            normal = ((index_a + index_b) % 2 == 0)
                         ? Vector2{1.0f, 0.0f}
                         : Vector2{0.0f, 1.0f};
        }

        const float overlap = minimum_distance - distance;
        const Vector2 correction = Vector2Scale(normal, overlap * 0.5f);

        a.current_position = Vector2Add(a.current_position, correction);
        b.current_position = Vector2Subtract(b.current_position, correction);
    }
}

void solve_collisions(std::vector<VerletObject> &verlet_objects)
{
    if (verlet_objects.size() < 2)
    {
        return; // No collisions possible with fewer than 2 objects.
    }
    float maximum_radius = 0.0f;
    for (const VerletObject &obj : verlet_objects)
    {
        maximum_radius = std::max(maximum_radius, obj.radius);
    }
    const float cell_size = std::max(2.0f * maximum_radius, 1.0f); // Ensure cell size is at least 1.0 to avoid division by zero.

    using Grid = std::unordered_map<Cell, std::vector<size_t>, CellHash>;

    // This simulation calls the solver on one thread, so retain its workspace
    // between calls instead of rebuilding it for every physics substep.
    static Grid grid;
    static std::vector<Cell> active_cells;
    static std::vector<Cell> particle_cells;

    particle_cells.resize(verlet_objects.size());

    constexpr int solver_iterations = 1;

    for (int iteration = 0; iteration < solver_iterations; ++iteration)
    {
        for (Cell &cell : active_cells)
        {
            grid.find(cell)->second.clear();
        }
        active_cells.clear();
        for (size_t i = 0; i < verlet_objects.size(); ++i)
        {
            const Cell cell = get_cell(verlet_objects[i].current_position, cell_size);
            particle_cells[i] = cell;
            auto bucket = grid.find(cell);
            if (bucket == grid.end())
            {
                bucket = grid.emplace(cell, std::vector<size_t>{}).first;
            }
            if (bucket->second.empty())
            {
                active_cells.push_back(cell);
            }
            bucket->second.push_back(i);
        }
        for (size_t i = 0; i < verlet_objects.size(); ++i)
        {
            // Use the cell recorded when the grid was built. During this
            // pass, earlier collision corrections may move the particle.
            const Cell home = particle_cells[i];

            for (int offset_y = -1; offset_y <= 1; ++offset_y)
            {
                for (int offset_x = -1; offset_x <= 1; ++offset_x)
                {
                    const Cell neighbor{
                        home.x + offset_x,
                        home.y + offset_y};

                    const auto found = grid.find(neighbor);
                    if (found == grid.end())
                    {
                        continue;
                    }

                    for (const size_t j : found->second)
                    {
                        // Each pair is handled once, not twice.
                        if (j <= i)
                        {
                            continue;
                        }

                        resolve_collision(verlet_objects[i], verlet_objects[j], i, j);
                    }
                }
            }
        }
    }
}