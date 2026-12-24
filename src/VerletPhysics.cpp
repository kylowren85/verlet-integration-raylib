#include "VerletPhysics.h"
#include "raymath.h"
#include <cstdlib>
#include <ctime>

const Vector2 gravity = {0.0, 981.0};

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
    Color color = ColorFromHSV((float)(rand() % 360), 0.3, 1.0);
    // color.a = 255;
    return color;
}

void update_position(VerletObject& obj, float dt)
{
    const Vector2 velocity = obj.current_position - obj.old_position;
    obj.old_position = obj.current_position;
    obj.current_position += Vector2Add(velocity, Vector2Scale(obj.acceleration, dt * dt)); // Verlet equation
    obj.acceleration = {0.0, 0.0}; // Acceleration is set to the correct value every frame.
}

void accelerate(VerletObject& obj, Vector2 acc)
{
    obj.acceleration += acc;
}

void draw_object(const VerletObject& obj)
{
    DrawCircleV(obj.current_position, obj.radius, obj.color);
}

void apply_gravity(VerletObject& obj)
{
    accelerate(obj, gravity);
}

void apply_circular_constraint(VerletObject& obj)
{
    const Vector2 position = {800, 450}; // Circular constraint's center
    const float radius = 400.0; // Circle radius
    const Vector2 to_obj = Vector2Subtract(obj.current_position, position);
    const float dist = Vector2Length(to_obj);
    if (dist > (radius - PARTICLE_RADIUS))
    {
        const Vector2 n = Vector2Normalize(to_obj);
        obj.current_position = Vector2Add(position, Vector2Scale(n, radius - PARTICLE_RADIUS));
    }
}

void apply_window_constraints(VerletObject& obj)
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

void solve_collisions(std::vector<VerletObject>& verlet_objects)
{
    const size_t object_count = verlet_objects.size();
    auto& object_container = verlet_objects;
    for (uint32_t i = 0; i < object_count; i++)
    {
        VerletObject& obj = object_container[i];
        for (uint32_t j = i + 1; j < object_count; j++)
        {
            VerletObject& other_obj = object_container[j];
            Vector2 collision_axis = Vector2Subtract(obj.current_position, other_obj.current_position);
            float dist = Vector2Length(collision_axis);
            if (dist < (obj.radius + other_obj.radius))
            {
                Vector2 n = Vector2Normalize(collision_axis);
                float delta = (obj.radius + other_obj.radius) - dist;
                obj.current_position = Vector2Add(obj.current_position, Vector2Scale(n, delta / 2));
                other_obj.current_position = Vector2Subtract(other_obj.current_position, Vector2Scale(n, delta / 2));
            }
        }
    }
}
