#pragma once

#include <ofMain.h>

#include "Items/ofModelNode.h"
#include "Particles/particleSystem.h"
#include "utils/ofGameNode.h"
#include "utils/ofLogModule.h"

class ArmAndHand : public ofGameNode, private ofLogModule {
public:
    explicit ArmAndHand();

    void setup();

    void update(float deltaTime) override;
    void draw(const ofShader* shader = nullptr) const;

    inline const FireParticleSystem& getFire() const { return fire; }
    inline void setShader(ofShader& shader) { lightShader = shader; }
private:
	mutable ofModelNode lantern;

    // Point on the hand (arm-local) that the lantern hangs from
    const glm::vec3 gripPoint = {0.16f, 0.3f, -1.12f};

    ofMesh armMesh;
    
    ofColor skinColor = ofColor(214, 176, 147);

    void generateMeshes();

    FireParticleSystem fire;

    ofShader lightShader;
};
