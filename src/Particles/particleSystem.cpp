#include "Particles/particleSystem.h"

ParticleSystem::ParticleSystem(const int _numParticles, const int _phase, const string& texturePath, const string& shaderPath) : numParticles(_numParticles), phase(_phase) {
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

void ParticleSystem::update(float deltaTime) {}

void ParticleSystem::draw() const {
    ofDisableArbTex();
    glDepthMask(GL_FALSE); // disable depth write
    ofEnableBlendMode(OF_BLENDMODE_ADD); // additive blending, good for fire

    ofPushMatrix();
    shader.begin();
  
    shader.setUniform1f("pSize",0.19); // particle point size
    shader.setUniform1f("t", ofGetElapsedTimef()); // time
    shader.setUniformTexture("texture0", tex.getTexture(), 1);
    ofMatrix4x4 modelMatrix = getGlobalTransformMatrix();
    ofMatrix4x4 modelViewMatrix = ofGetCurrentMatrix(OF_MATRIX_MODELVIEW);
    ofMatrix4x4 projectionMatrix = ofGetCurrentMatrix(OF_MATRIX_PROJECTION);
    ofMatrix4x4 mvp = projectionMatrix * modelViewMatrix * modelMatrix;

    shader.setUniformMatrix4f("MVP", mvp);

    vbo.draw(GL_POINTS, 0, positions.size());

    shader.end();

    ofPopMatrix();
    ofDisableBlendMode();
    glDepthMask(GL_TRUE);
}