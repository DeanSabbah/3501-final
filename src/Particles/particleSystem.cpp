#include "Particles/particleSystem.h"
#include "ofMath.h"

ParticleSystem::ParticleSystem(const int _numParticles, const float _phase, const float _particleSize, const string& texturePath, const string& shaderPath, const ofCamera& camera) : cam(camera), numParticles(_numParticles), phase(_phase), particleSize(_particleSize) {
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

    ofLogVerbose("ParticleSystem") << "Generating particle data.";
    generateParticles();
    ofLogVerbose("ParticleSystem") << "Generated particle data.";

    ofLogVerbose("ParticleSystem") << "Setting up VBO with particle data.";
    vbo.setVertexData(positions.data(), numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(1, &normals[0].x, 3, numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(2, phases.data(), 1, numParticles, GL_STATIC_DRAW);
    vbo.setAttributeData(3, ids.data(), 1, numParticles, GL_STATIC_DRAW);
    ofLogVerbose("ParticleSystem") << "VBO setup complete.";

    ofLogNotice("ParticleSystem") << "Particle system setup complete.";
}

void ParticleSystem::draw() const {
    glDepthMask(GL_FALSE);
    ofEnableBlendMode(blendMode);

    // shader.begin();

    vbo.draw(GL_POINTS, 0, positions.size());

    // shader.end();

    ofDisableBlendMode();
    glDepthMask(GL_TRUE);
}

glm::vec3 ParticleSystem::sphere_sample() {    
    // random sample from within a sphere
    glm::vec3 p;
    float radius = getScale().x;
    
    do {
        p = glm::vec3(
            ofRandom(-0.65f * radius, 0.65f * radius),
            ofRandom(-1.0f * radius, 1.0f * radius),
            ofRandom(-0.65f * radius, 0.65f * radius)
        );
    } while (glm::length2(p) > 1.0f);
    
    return p;
};

glm::vec3 ParticleSystem::circle_sample(float height) {
    // random sample from within a circle in the XZ plane at a given height
    glm::vec3 p;
    float radius = getScale().x;

    do {
        p = glm::vec3(
            ofRandom(-1 * radius, radius),
            height,
            ofRandom(-1 * radius, radius)
        );
    } while (glm::length2(glm::vec3(p.x, 0.0f, p.z)) > 1.0f);

    return p;
}