#pragma once

#include "VerletObject.h"
#include <vector>

class VerletSimulation
{
public:
    void run();

private:
    void initialize_particles();
    void spawn_particle();
    void update(float dt);

    int particle_count_ = 0;
    std::vector<VerletObject> verlet_objects_;
};
