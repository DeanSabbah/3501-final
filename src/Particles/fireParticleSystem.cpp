#include "Particles/particleSystem.h"

FireParticleSystem::FireParticleSystem() : ParticleSystem(2000, 2, "textures/Particles/fire/firesheet4x4.jpg", "shaders/fire/particle") {}

void FireParticleSystem::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        positions[i] = sphere_sample();
       
//        normals[i] = glm::normalize(positions[i]); // normalize puts them on the surface of a sphere
//        normals[i] = positions[i]; // plain position provides variable velocity
        normals[i] = positions[i]*2*length(positions[i]); // even less uniform, ones on the outside travelling even faster
        ids[i] = i;
        phases[i] = ofRandom(0, 1);
    }
}

glm::vec3 ParticleSystem::sphere_sample() {    
    // random sample from within a sphere
    glm::vec3 p;
    
    // use simple rejection sampling
    do {
        p = glm::vec3(
            ofRandom(-1.0f, 1.0f),
            ofRandom(-1.0f, 1.0f),
            ofRandom(-1.0f, 1.0f)
        );
    } while (glm::length2(p) > 1.0f); // is length^2 > 1? Failed, try again
    
    // out of the loop, must have found a legal sample
    
    return p;
}