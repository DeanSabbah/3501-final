#pragma once

#include <ofMain.h>

#include "utils/ofGameNode.h"
#include "utils/gameClock.h"
#include "utils/ofLogModule.h"

class ParticleSystem : public ofGameNode {
public:
    ParticleSystem(const int numParticles, const float phase, const float particleSize, const string& texturePath, const string& shaderPath);
    
    ~ParticleSystem() = default;
    
    void setup();

    virtual void draw() const;

    // inline glm::mat4 getTransform() const { return transform; }
protected:
    LOG_MODULE("ParticleSystem")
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

    static glm::vec3 sphere_sample(float radius);
    static glm::vec3 circle_sample(float radius, float height);
    static glm::vec3 cube_sample(float size); // Size of a single edge
};

class FireParticleSystem : public ParticleSystem {
public:
    FireParticleSystem();
    ~FireParticleSystem() = default;

    void setup();

    void update(float deltaTime) override;
    void draw() const override;
private:
    LOG_MODULE_OVERRIDE("FireParticleSystem")
    void generateParticles() override;
    void setUniforms() const;
};

// NOTE: I should have called this shadow or smt instead. It's so annoying to type 😭
class Silhouette : public ParticleSystem {
public:
    Silhouette(const ofCamera& cam);
    ~Silhouette() = default;
    void setup();

    void update(float deltaTime) override;
    void draw() const override;

    inline void toggleActive() { active = !active; }
    inline bool isActive() const { return active; }

    inline void setTarget(const glm::vec3& pos) { target = pos; hasTarget = true; }
private:
    LOG_MODULE_OVERRIDE("SilhouetteParticleSystem")
    ofTexture face;
    ofShader faceShader;
    ofPlanePrimitive facePlane;

    void generateParticles() override;

    float speed = 1.5f; // Dude is slow af
    bool active = false; // Whether the silhouette is currently active and should be drawn

    // For lightning room
    glm::vec3 target = {0, 0, 0};
    bool hasTarget = false;

    const ofCamera& player;
};

class RainParticles : public ParticleSystem {
public:
    RainParticles();

    void setup();

    void update(float deltaTime) override;
    void draw() const override;
private:
    LOG_MODULE_OVERRIDE("FireParticleSystem")
    void generateParticles() override;
    void setUniforms() const;
};