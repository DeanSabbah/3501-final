#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

#include "Player/MyCustomCamera.h"

class ArmAndHand : public ofNode{
public:
    explicit ArmAndHand(const MyCustomCamera& _parent);

    void update(float deltaTime);
    void draw() const;

private:
    const MyCustomCamera& parent;
	mutable ofxAssimpModelLoader lantern;

    ofMesh armMesh;
    
    ofColor skinColor = ofColor(214, 176, 147);

    glm::mat4 forearmTransform;
    glm::mat4 handTransform;

    void generateMeshes();
};
