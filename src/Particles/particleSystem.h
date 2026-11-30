#pragma once

#include <ofMain.h>

#include "utils/gameClock.h"

class ParticleSystem : public ofNode {
public:
    ParticleSystem(const int numParticles, const float phase, const string& texturePath, const string& shaderPath, const ofCamera& camera);
    virtual ~ParticleSystem() = default;
    
    void setup();

    void update(float deltaTime);
    virtual void draw() const;
protected:
    const ofCamera& cam;

    const int numParticles;
    const float phase;

    ofImage tex;
    ofShader shader;
    ofVbo vbo;

    vector<glm::vec3> positions;
    vector<glm::vec3> normals;
    vector<glm::float32> phases;
    vector<glm::float32> ids;
    
    virtual void generateParticles() = 0;
    glm::vec3 sphere_sample();
};

class FireParticleSystem : public ParticleSystem {
public:
    FireParticleSystem(const ofCamera& cam);
    ~FireParticleSystem() = default;

    void setup();

    void update(float deltaTime);
    void draw() const override;

private:
    void generateParticles() override;
};