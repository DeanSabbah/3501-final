#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

#include "Particles/particleSystem.h"

class ArmAndHand : public ofNode {
public:
    explicit ArmAndHand();

    void setup();

    void update(float deltaTime);
    void draw() const;

    inline const glm::mat4& getLanternTransform() const { return lanternTransform; }
    inline const FireParticleSystem& getFire() const { return fire; }
    inline void setShader(ofShader* shader) { lightShader = shader; }
private:
	mutable ofxAssimpModelLoader lantern;

    const glm::vec3 handPos = {0.16f, 0.3f, -1.12f};
    const float lanternScale = 1.8f;
    const glm::vec3 flameOffset = {-0.01f, -0.3f, 0.0f};

    glm::mat4 lanternTransform{1.0f}; // lantern model -> world, recomputed every update
    glm::quat lanternYaw{1.0f, 0.0f, 0.0f, 0.0f};

    void updateLanternTransform();

    ofMesh armMesh;
    
    ofColor skinColor = ofColor(214, 176, 147);

    void generateMeshes();

    FireParticleSystem fire;

    ofShader* lightShader = nullptr;
};
