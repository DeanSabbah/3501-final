#include "Particles/particleSystem.h"

ParticleSystem::ParticleSystem(const int _numParticles, const float _phase, const string& texturePath, const string& shaderPath, const ofCamera& camera) : cam(camera), numParticles(_numParticles), phase(_phase) {
    ofDisableArbTex();
    if(!tex.load(texturePath)) {
        ofLogError("ParticleSystem") << "Failed to load texture: " << texturePath;
    } else {
        ofLogNotice("ParticleSystem") << "Texture loaded successfully: " << texturePath;
    }
    // Just make shader that does nothing if one of them isn't needed
    if (!shader.load(shaderPath + ".vert", shaderPath + ".frag", shaderPath + ".geom")) {
        ofLogError("ParticleSystem") << "Failed to load shader";
    } else {
        ofLogNotice("ParticleSystem") << "Shader loaded successfully";
    }
}

void ParticleSystem::setup() {
    ofLogNotice("ParticleSystem") << "Setting up particle system with " << numParticles << " particles.";

    positions.resize(numParticles);
    normals.resize(numParticles);
    phases.resize(numParticles);
    ids.resize(numParticles);

    generateParticles();
    ofLogNotice("ParticleSystem") << "Generated particle data.";

    vbo.setVertexData(positions.data(), numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(1, &normals[0].x, 3, numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(2, phases.data(), 1, numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(3, ids.data(), 1, numParticles, GL_STATIC_DRAW);
}

void ParticleSystem::update(float deltaTime) {
    shader.begin();

    glm::mat4 fireTransform = glm::translate(
        glm::mat4(1.0f),
        getPosition()
    );

    shader.setUniform1f("pSize", 0.2f * getScale().x);
    shader.setUniform1f("t", ofGetElapsedTimef());
    shader.setUniform1f("phaseLen", phase);
    shader.setUniformTexture("texture0", tex.getTexture(), 1);

    shader.setUniformMatrix4f("MVP", cam.getModelViewProjectionMatrix() * fireTransform);

    shader.end();
}

void ParticleSystem::draw() const {
    glDepthMask(GL_FALSE);
    ofEnableBlendMode(OF_BLENDMODE_ADD);

    ofPushMatrix();
    shader.begin();

    vbo.draw(GL_POINTS, 0, positions.size());

    shader.end();

    ofPopMatrix();

    ofDisableBlendMode();
    glDepthMask(GL_TRUE);
}