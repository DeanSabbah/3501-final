#include "Player/ArmAndHand.h"

ArmAndHand::ArmAndHand() : fire() {}

void ArmAndHand::setup() {
    // Init Arm and Hand
    generateMeshes();
    
    setOrientation(glm::angleAxis(glm::radians(24.0f), glm::vec3(0.9f, 0.0f, 1.0f)));
    setPosition(-0.75f, -0.60f, -0.6f);

    // Init Lantern
    ofDisableArbTex();
    if(lantern.load("models/Lantern/scene.gltf")) {
		ofLogNotice("ArmAndHand") << "Lantern model loaded successfully.";
	} else {
		ofLogError("ArmAndHand") << "Failed to load lantern model.";
	}
	lantern.setRotation(0, 180, 0, 0, 1); // flip
    // lantern.setScale(0.001f, 0.001f, 0.001f);
    // lantern.setPosition(-0.08f, -0.26f, -0.53f);
    lantern.setPosition(0.0f, -1.0f, 0.0f);

    // Init Fire Particle System
    fire.setParent(*this);
    fire.setScale(0.25f);
    fire.setPosition( handPos - glm::vec3(0.0, 0.5, 0.0));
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

    glm::vec3 elbowUpperLeft(0.00f, 0.3f, 0.00f);
    glm::vec3 elbowUpperRight(0.12f, 0.2f, 0.00f);
    glm::vec3 elbowLowerRight(0.12f, 0.1f, 0.00f);
    glm::vec3 elbowLowerLeft(0.00f, 0.0f, 0.00f);

    glm::vec3 wristUpperLeft(0.00f, 0.3f, -1.0f);
    glm::vec3 wristUpperRight(0.12f, 0.2f, -1.0f);
    glm::vec3 wristLowerRight(0.12f, 0.1f, -1.0f);
    glm::vec3 wristLowerLeft(0.00f, 0.0f, -1.0f);

    glm::vec3 knuckleLeft(-0.04f, 0.35f, -1.12f);
    glm::vec3 knuckleMiddle(0.12f, 0.35f, -1.12f);
    glm::vec3 knuckleRight(0.18f, 0.35f, -1.12f);
    glm::vec3 thumbOuter(0.28f, 0.20f, -1.12f);
    glm::vec3 thumbInner(0.30f, 0.16f, -1.08f);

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
    fire.update(deltaTime);
}

void ArmAndHand::draw() const {
    lightShader->setUniformMatrix4f("worldMatrix", getGlobalTransformMatrix());
    lightShader->setUniform3f("objectColor", skinColor);
    lightShader->setUniform1f("armBoost", 0.1f); // Boost light for arm

    ofPushMatrix();
    ofPushStyle();
    ofMultMatrix(getGlobalTransformMatrix());
    ofSetColor(skinColor);

    armMesh.draw();

    ofPopStyle();
    ofPopMatrix();



    glm::vec3 worldPos = getGlobalTransformMatrix() * glm::vec4(handPos, 1.0f);

    glm::vec3 f = getGlobalOrientation() * glm::vec3(0.0f, 0.0f, -1.0f);
    // f.y = 0;
    // f = normalize(f);

    glm::mat4 transform = glm::translate(glm::mat4(1.0f), worldPos) * glm::rotate(glm::mat4(1.0f), std::atan2(-f.x, -f.z), glm::vec3(0.0f, 1.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(1.8f));

    lightShader->setUniformMatrix4f("worldMatrix", transform);
    lightShader->setUniform3f("objectColor", ofColor::black); // Reset object color to black
    lightShader->setUniform1f("armBoost", 0.0f); // Reset arm boost
    

    ofPushMatrix();
    ofMultMatrix(transform);

    lantern.drawFaces();

    ofPopMatrix();
}
