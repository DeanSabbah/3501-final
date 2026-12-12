#include "Particles/particleSystem.h"

RainParticles::RainParticles() : ParticleSystem(500, 2, 0.3f, "textures/Particles/Rain/pixel.png", "shaders/rain/particle") {
    blendMode = OF_BLENDMODE_ADD;
}

void RainParticles::setup() {
    LOG_NOTICE << "Setting up fire particle system.";
    ParticleSystem::setup();
    LOG_NOTICE << "Fire particle system setup complete.";
}

void RainParticles::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto pos = cube_sample(7.5);
        positions[i] = pos;
        normals[i] = glm::vec3(1.5, -3, 0) ;
        ids[i] = i;
        phases[i] = ofRandom(0, phase);
    }
}

void RainParticles::update(float deltaTime) {}

void RainParticles::setUniforms() const {
    shader.setUniform1f("pSize", particleSize);
    shader.setUniform1f("t", GameClock::time);
    shader.setUniform1f("phaseLen", phase);
    shader.setUniformTexture("texture0", tex.getTexture(), 1);
}

void RainParticles::draw() const {
    shader.begin();

    setUniforms();
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    ParticleSystem::draw();
    ofPopMatrix();

    shader.end();
}