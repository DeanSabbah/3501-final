#pragma once

#include <ofMain.h>

#include "ofTexture.h"
#include "utils/gameClock.h"

class ParticleSystem : public ofNode {
public:
    ParticleSystem(const int numParticles, const float phase, const float particleSize, const string& texturePath, const string& shaderPath);
    
    ParticleSystem(const ParticleSystem&);

    ~ParticleSystem() = default;
    
    void setup();

    virtual void update(float deltaTime) = 0;
    virtual void draw() const;

    // inline glm::mat4 getTransform() const { return transform; }
protected:
    const int numParticles;
    const float phase;
    const float particleSize;

    ofBlendMode blendMode = OF_BLENDMODE_ALPHA;

    ofImage tex;
    ofShader shader;
    ofVbo vbo;

    vector<glm::vec3> positions;
    vector<glm::vec3> normals;
    vector<glm::float32> phases;
    vector<glm::float32> ids;

    // glm::mat4 transform;
    
    virtual void generateParticles() = 0;

    glm::vec3 sphere_sample();
    glm::vec3 circle_sample(float height);
};

class FireParticleSystem : public ParticleSystem {
public:
    FireParticleSystem();
    ~FireParticleSystem() = default;

    void setup();

    void update(float deltaTime) override;
    void draw() const override;
    void drawDepth() const; // Depth-only pass for the flame core; call after draw()

private:
    void generateParticles() override;
    void setUniforms() const;
};

class Silhouette : public ParticleSystem {
public:
    Silhouette(const ofCamera& cam);
    ~Silhouette() = default;
    void setup();

    void update(float deltaTime) override;
    void draw() const override;

    inline void toggleActive() { active = !active; }
    inline bool isActive() const { return active; }
private:
    ofTexture face;
    ofShader faceShader;
    ofPlanePrimitive facePlane;

    void generateParticles() override;

    float speed = 1.5f; // Dude is slow af
    bool active = false; // Whether the silhouette is currently active and should be drawn

    const ofCamera& player; // Reference to the player camera, used to get the player's position
};