#include "Particles/particleSystem.h"

ParticleSystem::ParticleSystem(const int _numParticles, const int _phase, const string& texturePath, const string& shaderPath) : numParticles(_numParticles), phase(_phase) {
    positions.resize(numParticles);
    normals.resize(numParticles);
    phases.resize(numParticles);
    ids.resize(numParticles);
    
    particleTexture.load(texturePath);
    particleShader.load(shaderPath + ".vert", shaderPath + ".frag", shaderPath + ".geom");
}