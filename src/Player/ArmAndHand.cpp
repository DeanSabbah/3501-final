#include "Player/ArmAndHand.h"

ArmAndHand::ArmAndHand(const MyCustomCamera& _parent) : parent(_parent) {
    generateMeshes();

    forearmTransform = glm::rotate(
        glm::mat4(1.0f),
        glm::radians(12.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    if(lantern.load("models/Lantern/scene.gltf")) {
		ofLogNotice("ArmAndHand") << "Lantern model loaded successfully." << endl;
	} else {
		ofLogError("ArmAndHand") << "Failed to load lantern model." << endl;
	}
	lantern.setScale(0.0006f, 0.0006f, 0.0006f); // It's huge 😭
	lantern.setRotation(0, 180, 0, 0, 1); // flip
	lantern.setScaleNormalization(true);
}

void ArmAndHand::generateMeshes() {
    armMesh.clear();
    // handMesh.clear();
    armMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    // handMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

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

    // Calculate one flat normal per enum-indexed vertex for each visible surface.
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

    // Normals follow the enum's vertex order. Vertices shared by multiple
    // surfaces use the normal that represents the surface they belong to.
    armMesh.addNormal(topNormal);          // ELBOW_UPPER_LEFT
    armMesh.addNormal(topNormal);          // ELBOW_UPPER_RIGHT
    armMesh.addNormal(lowerRightNormal);   // ELBOW_LOWER_RIGHT
    armMesh.addNormal(lowerRightNormal);   // ELBOW_LOWER_LEFT
    armMesh.addNormal(topNormal);          // WRIST_UPPER_LEFT
    armMesh.addNormal(upperRightNormal);   // WRIST_UPPER_RIGHT
    armMesh.addNormal(lowerRightNormal);   // WRIST_LOWER_LEFT
    armMesh.addNormal(lowerRightNormal);   // WRIST_LOWER_RIGHT
    armMesh.addNormal(handKnuckleLeftNormal);         // KNUCKLE_LEFT
    armMesh.addNormal(handKnuckleMiddleNormal);         // KNUCKLE_MIDDLE
    armMesh.addNormal(handKnuckleRightNormal);         // KNUCKLE_RIGHT
    armMesh.addNormal(handThumbOuterNormal);         // THUMB_OUTER
    armMesh.addNormal(handThumbInnerNormal);         // THUMB_INNER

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
    
}

void ArmAndHand::draw() const {
    glm::vec3 origin = parent.getPosition()
        - parent.getqSide() * 1.45f
        - parent.getqUp() * 0.68f;

    glm::mat4 cameraTransform(1.0f);
    cameraTransform[0] = glm::vec4(parent.getqSide(), 0.0f);
    cameraTransform[1] = glm::vec4(parent.getqUp(), 0.0f);
    cameraTransform[2] = glm::vec4(parent.getqForward(), 0.0f);
    cameraTransform[3] = glm::vec4(origin, 1.0f);

    glm::mat4 forearmMatrix = cameraTransform * forearmTransform;

    ofPushStyle();

    ofPushMatrix();
    ofMultMatrix(forearmMatrix);

    ofSetColor(skinColor);
    armMesh.draw();
    // armMesh.drawWireframe();
    ofPopMatrix();

    ofPopStyle();

    // Place the lantern at the hand point in the arm's local coordinate system.
    // This point is intentionally in front of the hand model, rather than at
    // the arm/elbow origin.
    glm::vec3 lanternPosition = forearmMatrix * glm::vec4(1.02f, 0.48f, 1.12f, 1.0f);

    glm::vec3 facing = parent.getqForward();
    facing.y = 0.0f;
    if (glm::length(facing) > 0.0f) {
        facing = glm::normalize(facing);
    }

    // The neutral forward direction is -Z. Keep only the horizontal yaw
    // component; the lantern deliberately has no pitch or roll.
    float lanternYaw = std::atan2(facing.x, facing.z);
    glm::mat4 lanternTransform = glm::translate(glm::mat4(1.0f), lanternPosition)
                               * glm::rotate(glm::mat4(1.0f), lanternYaw, glm::vec3(0.0f, 1.0f, 0.0f));

    lantern.setPosition(0.0f, -0.80f, 0.0f);

    ofPushMatrix();
    ofMultMatrix(lanternTransform);
    lantern.drawFaces();
    ofPopMatrix();
}
