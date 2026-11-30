#include "Particles/particleSystem.h"

FireParticleSystem::FireParticleSystem(const ofCamera& cam) : ParticleSystem(150, 2, "textures/Particles/fire/firesheet4x4.jpg", "shaders/fire/particle", cam) {}

void FireParticleSystem::setup() {
    ParticleSystem::setup();
}

void FireParticleSystem::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto dir = sphere_sample();
        positions[i] = glm::vec3(0);
       
//        normals[i] = glm::normalize(positions[i]); // normalize puts them on the surface of a sphere
//        normals[i] = positions[i]; // plain position provides variable velocity
        normals[i] = dir*2*length(dir); // even less uniform, ones on the outside travelling even faster
        ids[i] = i;
        phases[i] = ofRandom(0, 1);
    }
}

void FireParticleSystem::update(float deltaTime) {
    setPosition(getPosition() + glm::vec3(0, 0.3f * deltaTime, 0));
    ParticleSystem::update(deltaTime);
}

void FireParticleSystem::draw() const {
    ParticleSystem::draw();
}


glm::vec3 ParticleSystem::sphere_sample() {    
    // random sample from within a sphere
    glm::vec3 p;
    float radius = getScale().x; // assuming uniform scale for simplicity
    
    // use simple rejection sampling
    do {
        p = glm::vec3(
            ofRandom(-0.65f * radius, 0.65f * radius),
            ofRandom(-1.0f * radius, 1.0f * radius),
            ofRandom(-0.65f * radius, 0.65f * radius)
        );
    } while (glm::length2(p) > 1.0f); // is length^2 > 1? Failed, try again
    
    // out of the loop, must have found a legal sample
    
    return p;
}