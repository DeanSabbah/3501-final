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
	lantern.disableMaterials();
	lantern.setScaleNormalization(false);
	lantern.setRotation(0, 180, 0, 0, 1); // cancels the loader's built-in 180 deg Z flip
	lantern.setPosition(0.0f, -0.45f, 0.0f);

    // Init Fire Particle System
    fire.setScale(0.4f);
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

    // Normals: each vertex gets the average of the normals of every distinct plane it touches.
    // Triangle winding isn't consistent, so each face normal is flipped to point away from the
    // arm's centre axis (clamped to the wrist for the hand) so the averaged normals don't cancel out.
    const size_t numVertices = armMesh.getNumVertices();
    std::vector<std::vector<glm::vec3>> vertexPlanes(numVertices);
    const auto& indices = armMesh.getIndices();
    for (size_t i = 0; i + 2 < indices.size(); i += 3) {
        const ofIndexType a = indices[i], b = indices[i + 1], c = indices[i + 2];
        const glm::vec3& va = armMesh.getVertex(a);
        const glm::vec3& vb = armMesh.getVertex(b);
        const glm::vec3& vc = armMesh.getVertex(c);

        glm::vec3 faceNormal = glm::normalize(glm::cross(vb - va, vc - va));
        const glm::vec3 centroid = (va + vb + vc) / 3.0f;
        const glm::vec3 axisPoint(0.06f, 0.15f, glm::clamp(centroid.z, -1.0f, 0.0f));
        if (glm::dot(faceNormal, centroid - axisPoint) < 0.0f) faceNormal = -faceNormal;

        for (ofIndexType v : {a, b, c}) {
            // Skip planes this vertex already has (e.g. the two triangles of a quad)
            bool seen = false;
            for (const glm::vec3& plane : vertexPlanes[v]) {
                if (glm::dot(plane, faceNormal) > 0.999f) { seen = true; break; }
            }
            if (!seen) vertexPlanes[v].push_back(faceNormal);
        }
    }

    for (size_t v = 0; v < numVertices; ++v) {
        glm::vec3 sum(0.0f);
        for (const glm::vec3& plane : vertexPlanes[v]) sum += plane;
        armMesh.addNormal(glm::length(sum) > 0.0f ? glm::normalize(sum) : glm::vec3(0.0f, 1.0f, 0.0f));
    }

    for(int i = 0; i < armMesh.getNumVertices(); i++) {
        armMesh.addColor(skinColor);
    }

    // For testing
    // armMesh.addColors({
    //     skinColor, ofColor::orange, ofColor::blue, ofColor::red,
    //     ofColor::yellow, ofColor::hotPink, ofColor::white, ofColor::cyan,
    //     ofColor::magenta, ofColor::black, ofColor::gray, ofColor::darkTurquoise,
    //     ofColor::green
    // });
}

void ArmAndHand::updateLanternTransform() {
    glm::vec3 worldPos = getGlobalTransformMatrix() * glm::vec4(handPos, 1.0f);

    // Lantern hangs upright, so it only follows the camera's yaw, not its pitch
    glm::vec3 f = getGlobalOrientation() * glm::vec3(0.0f, 0.0f, -1.0f);
    lanternYaw = glm::angleAxis(std::atan2(-f.x, -f.z), glm::vec3(0.0f, 1.0f, 0.0f));

    lanternTransform = glm::translate(glm::mat4(1.0f), worldPos) * glm::mat4_cast(lanternYaw) * glm::scale(glm::mat4(1.0f), glm::vec3(lanternScale));
}

void ArmAndHand::update(float deltaTime) {
    updateLanternTransform();

    // Keep the flame inside the lantern
    fire.setGlobalPosition(glm::vec3(lanternTransform * glm::vec4(flameOffset, 1.0f)));
    fire.setGlobalOrientation(lanternYaw);
    fire.update(deltaTime);
}

void ArmAndHand::draw() const {
    lightShader.setUniform3f("objectColor", skinColor);
    lightShader.setUniform1i("useTexture", 0); // Arm has no texture/texcoords

    ofPushMatrix();
    ofPushStyle();
    ofMultMatrix(getGlobalTransformMatrix());
    ofSetColor(skinColor);

    armMesh.draw();

    ofPopStyle();
    ofPopMatrix();    

    lightShader.setUniform3f("objectColor", ofColor::black);
    lightShader.setUniform1i("useTexture", 1); // Lantern is textured

    ofPushMatrix();
    ofMultMatrix(lanternTransform);

    lantern.drawFaces();

    ofPopMatrix();
}
