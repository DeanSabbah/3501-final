#pragma once

#include <ofMain.h>

class ParticleSystem : public ofNode {
public:
    ParticleSystem(const int numParticles, const int phase, const string& texturePath, const string& shaderPath);
    virtual ~ParticleSystem() = default;
    
    void setup();

    void update(float deltaTime);
    void draw() const;
protected:
    const int numParticles;
    const int phase;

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
    FireParticleSystem();
    ~FireParticleSystem() = default;
private:
    void generateParticles() override;
};