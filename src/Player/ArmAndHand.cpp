#include "Player/ArmAndHand.h"
#include "fwd.hpp"

ArmAndHand::ArmAndHand(const MyCustomCamera& _parent) : parent(_parent), fire(parent){
    // Init Arm and Hand
    generateMeshes();

    forearmTransform = glm::rotate(
        glm::mat4(1.0f),
        glm::radians(12.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    // Inin Lantern
    ofDisableArbTex();
    if(lantern.load("models/Lantern/scene.gltf")) {
		ofLogNotice("ArmAndHand") << "Lantern model loaded successfully.";
	} else {
		ofLogError("ArmAndHand") << "Failed to load lantern model.";
	}
	lantern.setRotation(0, 180, 0, 0, 1); // flip
	lantern.setScaleNormalization(true);

    // Init Fire Particle System
    fire.setScale(0.25f);
    fire.setup();
}

void ArmAndHand::generateMeshes() {
    armMesh.clear();
    armMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    // Vertex indicies
    enum vertices {
        ELBOW_UPPER_LEFT,
        ELBOW_UPPER_RIGHT,
        ELBOW_LOWER_RIGHT,
        ELBOW_LOWER_LEFT,
        WRIST_UPPER_LEFT,
        WRIST_UPPER_RIGHT,
        WRIST_LOWER_LEFT,
        WRIST_LOWER_RIGHT,
        KNUCKLE_LEFT,
        KNUCKLE_MIDDLE,
        KNUCKLE_RIGHT,
        THUMB_OUTER,
        THUMB_INNER
    };

    glm::vec3 elbowUpperLeft(0.96f, 0.3f, 0.02f);
    glm::vec3 elbowUpperRight(1.08f, 0.2f, 0.02f);
    glm::vec3 elbowLowerRight(1.08f, 0.1f, 0.02f);
    glm::vec3 elbowLowerLeft(0.96f, 0.0f, 0.02f);

    glm::vec3 wristUpperLeft(0.96f, 0.5f, 1.0f);
    glm::vec3 wristUpperRight(1.08f, 0.4f, 1.0f);
    glm::vec3 wristLowerRight(1.08f, 0.3f, 1.0f);
    glm::vec3 wristLowerLeft(0.96f, 0.2f, 1.0f);

    glm::vec3 knuckleLeft(0.92f, 0.55f, 1.12f);
    glm::vec3 knuckleMiddle(1.08f, 0.55f, 1.12f);
    glm::vec3 knuckleRight(1.14f, 0.55f, 1.12f);
    glm::vec3 thumbOuter(1.18f, 0.40f, 1.12f);
    glm::vec3 thumbInner(1.16f, 0.40f, 1.08f);

    armMesh.addVertices({
        elbowUpperLeft, elbowUpperRight, elbowLowerRight, elbowLowerLeft,
        wristUpperLeft, wristUpperRight, wristLowerLeft, wristLowerRight,
        knuckleLeft, knuckleMiddle, knuckleRight, thumbOuter, thumbInner
    });

    // FIXME: Calculate normals for verticies with more than 2 edges
    glm::vec3 topNormal = glm::normalize(glm::cross(
        armMesh.getVertex(ELBOW_UPPER_RIGHT) - armMesh.getVertex(ELBOW_UPPER_LEFT),
        armMesh.getVertex(WRIST_UPPER_LEFT) - armMesh.getVertex(ELBOW_UPPER_LEFT)
    ));

    glm::vec3 upperRightNormal = glm::normalize(glm::cross(
        armMesh.getVertex(ELBOW_UPPER_RIGHT) - armMesh.getVertex(WRIST_UPPER_RIGHT),
        armMesh.getVertex(WRIST_LOWER_RIGHT) - armMesh.getVertex(WRIST_UPPER_RIGHT)
    ));

    glm::vec3 lowerRightNormal = glm::normalize(glm::cross(
        armMesh.getVertex(ELBOW_LOWER_RIGHT) - armMesh.getVertex(WRIST_LOWER_RIGHT),
        armMesh.getVertex(WRIST_LOWER_LEFT) - armMesh.getVertex(WRIST_LOWER_RIGHT)
    ));

    glm::vec3 handKnuckleLeftNormal = glm::normalize(glm::cross(
        armMesh.getVertex(KNUCKLE_MIDDLE) - armMesh.getVertex(KNUCKLE_LEFT),
        armMesh.getVertex(WRIST_UPPER_RIGHT) - armMesh.getVertex(KNUCKLE_LEFT)
    ));

    glm::vec3 handKnuckleMiddleNormal = glm::normalize(glm::cross(
        armMesh.getVertex(KNUCKLE_RIGHT) - armMesh.getVertex(KNUCKLE_MIDDLE),
        armMesh.getVertex(WRIST_UPPER_RIGHT) - armMesh.getVertex(KNUCKLE_MIDDLE)
    ));

    glm::vec3 handKnuckleRightNormal = glm::normalize(glm::cross(
        armMesh.getVertex(THUMB_INNER) - armMesh.getVertex(KNUCKLE_RIGHT),
        armMesh.getVertex(WRIST_UPPER_RIGHT) - armMesh.getVertex(KNUCKLE_RIGHT)
    ));

    glm::vec3 handThumbOuterNormal = glm::normalize(glm::cross(
        armMesh.getVertex(THUMB_INNER) - armMesh.getVertex(THUMB_OUTER),
        armMesh.getVertex(WRIST_UPPER_RIGHT) - armMesh.getVertex(THUMB_OUTER)
    ));

    glm::vec3 handThumbInnerNormal = glm::normalize(glm::cross(
        armMesh.getVertex(WRIST_LOWER_RIGHT) - armMesh.getVertex(THUMB_INNER),
        armMesh.getVertex(WRIST_UPPER_RIGHT) - armMesh.getVertex(THUMB_INNER)
    ));

    armMesh.addNormal(topNormal);               // ELBOW_UPPER_LEFT
    armMesh.addNormal(topNormal);               // ELBOW_UPPER_RIGHT
    armMesh.addNormal(lowerRightNormal);        // ELBOW_LOWER_RIGHT
    armMesh.addNormal(lowerRightNormal);        // ELBOW_LOWER_LEFT
    armMesh.addNormal(topNormal);               // WRIST_UPPER_LEFT
    armMesh.addNormal(upperRightNormal);        // WRIST_UPPER_RIGHT
    armMesh.addNormal(lowerRightNormal);        // WRIST_LOWER_LEFT
    armMesh.addNormal(lowerRightNormal);        // WRIST_LOWER_RIGHT
    armMesh.addNormal(handKnuckleLeftNormal);   // KNUCKLE_LEFT
    armMesh.addNormal(handKnuckleMiddleNormal); // KNUCKLE_MIDDLE
    armMesh.addNormal(handKnuckleRightNormal);  // KNUCKLE_RIGHT
    armMesh.addNormal(handThumbOuterNormal);    // THUMB_OUTER
    armMesh.addNormal(handThumbInnerNormal);    // THUMB_INNER

    // Top surface.
    armMesh.addTriangle(WRIST_UPPER_RIGHT, ELBOW_UPPER_RIGHT, ELBOW_UPPER_LEFT);
    armMesh.addTriangle(WRIST_UPPER_RIGHT, ELBOW_UPPER_LEFT, WRIST_UPPER_LEFT);

    // Upper-right surface.
    armMesh.addTriangle(WRIST_UPPER_RIGHT, ELBOW_UPPER_RIGHT, ELBOW_LOWER_RIGHT);
    armMesh.addTriangle(WRIST_UPPER_RIGHT, ELBOW_LOWER_RIGHT, WRIST_LOWER_RIGHT);

    // Lower-right surface.
    armMesh.addTriangle(WRIST_LOWER_RIGHT, ELBOW_LOWER_RIGHT, ELBOW_LOWER_LEFT);
    armMesh.addTriangle(WRIST_LOWER_RIGHT, ELBOW_LOWER_LEFT, WRIST_LOWER_LEFT);

    // Hand surface.
    armMesh.addTriangle(WRIST_UPPER_LEFT, KNUCKLE_LEFT, WRIST_UPPER_RIGHT);
    armMesh.addTriangle(KNUCKLE_LEFT, KNUCKLE_MIDDLE, WRIST_UPPER_RIGHT);
    armMesh.addTriangle(WRIST_UPPER_RIGHT, KNUCKLE_MIDDLE, KNUCKLE_RIGHT);
    armMesh.addTriangle(WRIST_UPPER_RIGHT, KNUCKLE_RIGHT, THUMB_INNER);
    armMesh.addTriangle(WRIST_UPPER_RIGHT, WRIST_LOWER_RIGHT, THUMB_INNER);
    armMesh.addTriangle(KNUCKLE_RIGHT, THUMB_INNER, THUMB_OUTER);
    armMesh.addTriangle(THUMB_INNER, WRIST_LOWER_RIGHT, WRIST_LOWER_LEFT);

    // For testing
    // armMesh.addColors({
    //     skinColor, ofColor::orange, ofColor::blue, ofColor::red,
    //     ofColor::yellow, ofColor::hotPink, ofColor::white, ofColor::cyan,
    //     ofColor::magenta, ofColor::black, ofColor::gray, ofColor::darkTurquoise,
    //     ofColor::green
    // });
}

void ArmAndHand::update(float deltaTime) {
    glm::vec3 origin = parent.getPosition()
        - parent.getqSide() * 1.45f
        - parent.getqUp() * 0.68f;

    glm::mat4 cameraTransform(1.0f);
    cameraTransform[0] = glm::vec4(parent.getqSide(), 0.0f);
    cameraTransform[1] = glm::vec4(parent.getqUp(), 0.0f);
    cameraTransform[2] = glm::vec4(parent.getqForward(), 0.0f);
    cameraTransform[3] = glm::vec4(origin, 1.0f);

    forearmMatrix = cameraTransform * forearmTransform;

    setPosition(origin);
    setOrientation(glm::quat_cast(glm::mat3(forearmMatrix)));

    glm::vec3 lanternPosition = forearmMatrix * glm::vec4(1.02f, 0.48f, 1.12f, 1.0f);

    lantern.setPosition(lanternPosition.x, lanternPosition.y, lanternPosition.z);

    glm::vec3 facing = parent.getqForward();
    facing.y = 0.0f;
    if (glm::length(facing) > 0.0f) {
        facing = glm::normalize(facing);
    }

    glm::quat orientation = glm::quatLookAt(facing, glm::vec3(0.0f, 1.0f, 0.0f));

    lanternTransform = glm::translate(glm::mat4(1.0f), lanternPosition)
                     * glm::rotate(glm::mat4(1.0f), std::atan2(facing.x, facing.z), glm::vec3(0.0f, 1.0f, 0.0f))
                     * glm::scale(glm::mat4(1.0f), glm::vec3(1.3f));

    fire.setPosition(lanternPosition + glm::vec3(0, -0.4f, 0));
    fire.setOrientation(orientation);
    fire.update(deltaTime);
}

void ArmAndHand::draw() const {

    lightShader->setUniformMatrix4f("worldMatrix", forearmMatrix);
    lightShader->setUniform3f("objectColor", skinColor);
    lightShader->setUniform1f("armBoost", 0.1f); // Boost light for arm

    armMesh.draw();

    lightShader->setUniformMatrix4f("worldMatrix", lanternTransform);
    lightShader->setUniform3f("objectColor", ofColor::black); // Reset object color to black
    lightShader->setUniform1f("armBoost", 0.0f); // Reset arm boost
    
    // ofPushMatrix();
    // ofMultMatrix(lanternTransform);
    lantern.drawFaces();
    // ofPopMatrix();
}
