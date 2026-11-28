#pragma once

#include <ofMain.h>

class ParticleSystem : public ofNode {
public:
    ParticleSystem(const int numParticles, const int phase, const string& texturePath, const string& shaderPath);
    void update(float deltaTime);
    void draw() const;

    void setPosition(const glm::vec3& pos);
    void setOrientation(const glm::quat& orient);
private:
    const int numParticles;
    const int phase;

    ofImage particleTexture;
    ofShader particleShader;
    ofVbo vbo;

    vector<glm::vec3> positions;
    vector<glm::vec3> normals;
    vector<glm::float32> phases;
    vector<glm::float32> ids;
    
    virtual void generateParticles() = 0;
};