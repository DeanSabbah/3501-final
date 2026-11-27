#pragma once

#include <ofMain.h>

class ArmAndHand {
public:
    ArmAndHand();

    void draw(const glm::vec3& cameraPosition,
              const glm::vec3& cameraSide,
              const glm::vec3& cameraUp,
              const glm::vec3& cameraForward);

private:
    ofMesh armMesh;
    //ofMesh handMesh;
    ofColor skinColor = ofColor(214, 176, 147);

    glm::mat4 forearmTransform;
    glm::mat4 handTransform;

    void generateMeshes();
};
