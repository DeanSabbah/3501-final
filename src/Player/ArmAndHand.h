#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

#include "Particles/particleSystem.h"
#include "fwd.hpp"

class ArmAndHand : public ofNode {
public:
    explicit ArmAndHand();

    void setup();

    void update(float deltaTime);
    void draw() const;

    // inline const glm::mat4& getLanternTransform() const { return lanternTransform; }
    inline const FireParticleSystem& getFire() const { return fire; }
    inline void setShader(ofShader* shader) { lightShader = shader; }
private:
	mutable ofxAssimpModelLoader lantern;

    const glm::vec3 handPos = {0.16f, 0.3f, -1.12f};

    ofMesh armMesh;
    
    ofColor skinColor = ofColor(214, 176, 147);

    void generateMeshes();

    FireParticleSystem fire;

    ofShader* lightShader = nullptr;
};
