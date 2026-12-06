#include "Particles/particleSystem.h"
#include "ofGraphics.h"

FireParticleSystem::FireParticleSystem() : ParticleSystem(100, 2, 0.2f, "textures/Particles/fire/firesheet4x4.jpg", "shaders/fire/particle") {
    blendMode = OF_BLENDMODE_ADD;
}

void FireParticleSystem::setup() {
    ofLogNotice("FireParticleSystem") << "Setting up fire particle system.";
    ParticleSystem::setup();
    ofLogNotice("FireParticleSystem") << "Fire particle system setup complete.";
}

void FireParticleSystem::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto dir = sphere_sample(getScale().x);
        positions[i] = glm::vec3(0);
        normals[i] = dir*2*length(dir);
        ids[i] = i;
        phases[i] = ofRandom(0, phase);
    }
}

void FireParticleSystem::update(float deltaTime) {
    // transform = glm::translate(glm::mat4(1.0f), getGlobalPosition());
}

void FireParticleSystem::setUniforms() const {
    shader.setUniform1f("pSize", particleSize * getScale().x);
    shader.setUniform1f("t", GameClock::time);
    shader.setUniform1f("phaseLen", phase);
    shader.setUniformTexture("texture0", tex.getTexture(), 1);
}

void FireParticleSystem::draw() const {
    shader.begin();

    setUniforms();
    shader.setUniform1i("depthOnly", 0);
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    ParticleSystem::draw();
    ofPopMatrix();

    shader.end();
}