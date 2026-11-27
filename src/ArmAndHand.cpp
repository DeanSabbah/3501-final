#include "ArmAndHand.h"

ArmAndHand::ArmAndHand() {
    generateMeshes();

    forearmTransform = glm::rotate(
        glm::mat4(1.0f),
        glm::radians(12.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    // handTransform = glm::translate(
    //     glm::mat4(1.0f),
    //     glm::vec3(0.82f, 0.13f, 0.25f)
    // );
}

void ArmAndHand::generateMeshes() {
    armMesh.clear();
    // handMesh.clear();
    armMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    // handMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    glm::vec3 elbowUpperLeft(0.96f, 0.3f, -0.02f);
    glm::vec3 elbowUpperRight(1.08f, 0.2f, -0.02f);
    glm::vec3 elbowLowerRight(1.08f, 0.1f, -0.02f);
    glm::vec3 elbowLowerLeft(0.96f, 0.0f, -0.02f);

    glm::vec3 wristUpperLeft(0.96f, 0.3f, -1.0f);
    glm::vec3 wristUpperRight(1.08f, 0.2f, -1.0f);
    glm::vec3 wristLowerLeft(0.96f, 0.1f, -1.0f);
    glm::vec3 wristLowerRight(1.08f, 0.0f, -1.0f);

    // Top surface.
    int base = armMesh.getNumVertices();
    std::vector<glm::vec3> topQuad = {
        wristUpperRight, elbowUpperRight, elbowUpperLeft, wristUpperLeft
    };
    armMesh.addVertices(topQuad);
    glm::vec3 topNormal = glm::normalize(glm::cross(topQuad[1] - topQuad[0], topQuad[2] - topQuad[0]));
    armMesh.addNormal(topNormal);
    armMesh.addNormal(topNormal);
    armMesh.addNormal(topNormal);
    armMesh.addNormal(topNormal);
    armMesh.addTriangle(base, base + 1, base + 2);
    armMesh.addTriangle(base, base + 2, base + 3);

    // Upper-right surface.
    base = armMesh.getNumVertices();
    std::vector<glm::vec3> upperRightQuad = {
        wristUpperRight, elbowUpperRight, elbowLowerRight, wristLowerRight
    };
    armMesh.addVertices(upperRightQuad);
    glm::vec3 upperRightNormal = glm::normalize(glm::cross(upperRightQuad[1] - upperRightQuad[0], upperRightQuad[2] - upperRightQuad[0]));
    armMesh.addNormal(upperRightNormal);
    armMesh.addNormal(upperRightNormal);
    armMesh.addNormal(upperRightNormal);
    armMesh.addNormal(upperRightNormal);
    armMesh.addTriangle(base, base + 1, base + 2);
    armMesh.addTriangle(base, base + 2, base + 3);

    // Lower-right surface.
    base = armMesh.getNumVertices();
    std::vector<glm::vec3> lowerRightQuad = {
        wristLowerRight, elbowLowerRight, elbowLowerLeft, wristLowerLeft
    };
    armMesh.addVertices(lowerRightQuad);
    glm::vec3 lowerRightNormal = glm::normalize(glm::cross(lowerRightQuad[1] - lowerRightQuad[0], lowerRightQuad[2] - lowerRightQuad[0]));
    armMesh.addNormal(lowerRightNormal);
    armMesh.addNormal(lowerRightNormal);
    armMesh.addNormal(lowerRightNormal);
    armMesh.addNormal(lowerRightNormal);
    armMesh.addTriangle(base, base + 1, base + 2);
    armMesh.addTriangle(base, base + 2, base + 3);

    // // Hand is local to the hand node; the node offset places it at the wrist.
    // glm::vec3 h0(-0.02f, -0.09f, -0.13f);
    // glm::vec3 h1(0.28f, -0.06f, -0.13f);
    // glm::vec3 h2(0.30f, 0.16f, -0.13f);
    // glm::vec3 h3(-0.02f, 0.14f, -0.13f);

    // base = handMesh.getNumVertices();
    // handMesh.addVertices({h0, h1, h2, h3});
    // handMesh.addTriangle(base, base + 1, base + 2);
    // handMesh.addTriangle(base, base + 2, base + 3);
    
    glm::vec3 knuckleLeft(0.92f, 0.33f, -1.12f);
    glm::vec3 knuckleMiddle(1.08f, 0.35f, -1.12f);
    glm::vec3 knuckleRight(1.14f, 0.33f, -1.12f);
    glm::vec3 thumbOuter(1.18f, 0.20f, -1.12f);
    glm::vec3 thumbInner(1.16f, 0.20f, -1.08f);

    base = armMesh.getNumVertices();
    armMesh.addVertices({wristUpperLeft, knuckleLeft, wristUpperRight});
    glm::vec3 handNormal = glm::normalize(glm::cross(
        knuckleLeft - wristUpperLeft,
        wristUpperRight - wristUpperLeft
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);

    base = armMesh.getNumVertices();
    armMesh.addVertices({knuckleLeft, knuckleMiddle, wristUpperRight});
    handNormal = glm::normalize(glm::cross(
        knuckleMiddle - knuckleLeft,
        wristUpperRight - knuckleLeft
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);

    base = armMesh.getNumVertices();
    armMesh.addVertices({wristUpperRight, knuckleMiddle, knuckleRight});
    handNormal = glm::normalize(glm::cross(
        knuckleMiddle - wristUpperRight,
        knuckleRight - wristUpperRight
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);

    base = armMesh.getNumVertices();
    armMesh.addVertices({wristUpperRight, knuckleRight, thumbInner});
    handNormal = glm::normalize(glm::cross(
        knuckleRight - wristUpperRight,
        thumbInner - wristUpperRight
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);

    base = armMesh.getNumVertices();
    armMesh.addVertices({knuckleRight, thumbInner, thumbOuter});
    handNormal = glm::normalize(glm::cross(
        thumbInner - knuckleRight,
        thumbOuter - knuckleRight
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);

    base = armMesh.getNumVertices();
    armMesh.addVertices({thumbInner, wristLowerRight, wristLowerLeft});
    handNormal = glm::normalize(glm::cross(
        wristLowerRight - thumbInner,
        wristLowerLeft - thumbInner
    ));
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addNormal(handNormal);
    armMesh.addTriangle(base, base + 1, base + 2);
}

void ArmAndHand::draw(const glm::vec3& cameraPosition,
                      const glm::vec3& cameraSide,
                      const glm::vec3& cameraUp,
                      const glm::vec3& cameraForward) {
    glm::vec3 origin = cameraPosition
        + cameraForward
        - cameraSide * 1.25f
        - cameraUp * 0.62f;

    glm::mat4 cameraTransform(1.0f);
    cameraTransform[0] = glm::vec4(cameraSide, 0.0f);
    cameraTransform[1] = glm::vec4(cameraUp, 0.0f);
    cameraTransform[2] = glm::vec4(cameraForward, 0.0f);
    cameraTransform[3] = glm::vec4(origin, 1.0f);

    glm::mat4 forearmMatrix = cameraTransform * forearmTransform;
    // glm::mat4 handMatrix = forearmMatrix;// * handTransform;

    ofPushStyle();

    ofPushMatrix();
    ofMultMatrix(forearmMatrix);
    ofSetColor(skinColor);
    armMesh.draw();
    ofPopMatrix();

    ofPopStyle();

    // ofPushStyle();

    // ofPushMatrix();
    // ofMultMatrix(handMatrix);
    // ofSetColor(ofColor::green);
    // handMesh.draw();
    // ofPopMatrix();

    // ofPopStyle();
}
