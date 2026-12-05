#include "Particles/particleSystem.h"
#include "ofGraphics.h"

FireParticleSystem::FireParticleSystem() : ParticleSystem(150, 2, 0.2f, "textures/Particles/fire/firesheet4x4.jpg", "shaders/fire/particle") {
    blendMode = OF_BLENDMODE_ADD;
}

void FireParticleSystem::setup() {
    ofLogNotice("FireParticleSystem") << "Setting up fire particle system.";
    ParticleSystem::setup();
    ofLogNotice("FireParticleSystem") << "Fire particle system setup complete.";
}

void FireParticleSystem::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto dir = sphere_sample();
        positions[i] = glm::vec3(0);
        normals[i] = dir*2*length(dir); // even less uniform, ones on the outside travelling even faster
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
    // modelViewProjectionMatrix is uploaded by OF, and includes the ofMultMatrix below
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    ParticleSystem::draw();
    ofPopMatrix();

    shader.end();
}

// Writes depth (no colour) for the bright core of the flame, so transparent particles drawn
// afterwards (e.g. the silhouette's smoke) are hidden behind the flame but still cover it
// when they are in front. Call after draw().
void FireParticleSystem::drawDepth() const {
    shader.begin();

    setUniforms();
    shader.setUniform1i("depthOnly", 1);

    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_TRUE);

    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    vbo.draw(GL_POINTS, 0, positions.size());
    ofPopMatrix();

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    shader.end();
}