#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

#include "Player/MyCustomCamera.h"
#include "Particles/particleSystem.h"
#include "fwd.hpp"

class ArmAndHand : public ofNode {
public:
    explicit ArmAndHand(const MyCustomCamera& _parent);

    void update(float deltaTime);
    void draw() const;

    inline const glm::mat4& getLanternTransform() const { return lanternTransform; }
    inline const FireParticleSystem& getFire() const { return fire; }
    inline void setShader(ofShader* shader) { lightShader = shader; }
private:
    const MyCustomCamera& parent;
	mutable ofxAssimpModelLoader lantern;

    ofMesh armMesh;
    
    ofColor skinColor = ofColor(214, 176, 147);

    glm::mat4 forearmMatrix;
    glm::mat4 forearmTransform;
    glm::mat4 handTransform;
    glm::mat4 lanternTransform;

    void generateMeshes();

    FireParticleSystem fire;

    ofShader* lightShader = nullptr;
};
