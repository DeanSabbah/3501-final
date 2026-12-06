#include "Building/door.h"

DoubleDoor::DoubleDoor(float _height, float _width) : Door(_height, _width) {
    generateDoorMesh();
    setup();
}

DoubleDoor::DoubleDoor() : DoubleDoor(DEFAULT_DOOR_HEIGHT, DEFAULT_DOOR_WIDTH * 2) {
    // Default constructor
}

glm::mat4 DoubleDoor::leafTransform(bool right) const {
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const float angle = glm::radians(currentAngle);

    if (!right) {
        return glm::rotate(glm::mat4(1.0f), angle, up);
    }

    return glm::translate(glm::mat4(1.0f), glm::vec3(width, 0.0f, 0.0f))
         * glm::rotate(glm::mat4(1.0f), -angle, up)
         * glm::scale(glm::mat4(1.0f), glm::vec3(-1.0f, 1.0f, 1.0f));
}

void DoubleDoor::draw() const {
    doorTexture.bind();

    for (bool right : {false, true}) {
        ofPushMatrix();
        ofMultMatrix(getGlobalTransformMatrix() * leafTransform(right));

        leafMesh.draw();

        ofPopMatrix();
    }

    doorTexture.unbind();
}

void DoubleDoor::update(float deltaTime) {
    if(!soundQueue.empty()) {
        if(!soundQueue.front()->isPlaying() && soundQueue.front() != lastPlayed) {
            soundQueue.front()->play();
            lastPlayed = soundQueue.front();
        } else if (!soundQueue.front()->isPlaying()) {
            soundQueue.pop_front();
            lastPlayed = nullptr; // Reset so that the same sound can be played in a row
        }
    } else lastPlayed = nullptr;
    
    constexpr float OPEN_ANGLE_DEGREES = 105.0f;

    if(GameClock::time - (swingTimer + swingSpeed) >= 0.01f) {
        swingTimer = std::numeric_limits<float>::max();
        if(locked) soundQueue.push_back(&lockSound);
    }

    // Same swing as SingleDoor, but the angle is applied per leaf in leafTransform,
    // so the node's own orientation (its placement in the room) is left alone
    currentAngle += (1 - open * 2) * fmin(OPEN_ANGLE_DEGREES * (open) - currentAngle * (1 - open * 2), swingSpeed * OPEN_ANGLE_DEGREES * deltaTime);
}

void DoubleDoor::generateDoorMesh() {
    leafMesh.clear();
    leafMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    const float leafWidth = width * 0.5f;

    leafMesh.addVertex(glm::vec3(0.0f,      0.0f,   0.0f));
    leafMesh.addVertex(glm::vec3(leafWidth, 0.0f,   0.0f));
    leafMesh.addVertex(glm::vec3(0.0f,      height, 0.0f));
    leafMesh.addVertex(glm::vec3(leafWidth, height, 0.0f));

    leafMesh.addTexCoord(glm::vec2(0.0f, 1.0f));
    leafMesh.addTexCoord(glm::vec2(1.0f, 1.0f));
    leafMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    leafMesh.addTexCoord(glm::vec2(1.0f, 0.0f));

    for (int i = 0; i < 4; i++) {
        leafMesh.addNormal(glm::vec3(0.0f, 0.0f, 1.0f));
    }

    leafMesh.addTriangle(0, 1, 2);
    leafMesh.addTriangle(1, 3, 2);
}

bool DoubleDoor::isColliding(const glm::vec3& other) const {
    const glm::vec3 otherPos(other.x, 0.0f, other.z); // Ignore y-axis for collision detection

    for (bool right : {false, true}) {
        const glm::mat4 m = getGlobalTransformMatrix() * leafTransform(right);
        glm::vec3 hinge = m * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
        glm::vec3 tip   = m * glm::vec4(width * 0.5f, 0.0f, 0.0f, 1.0f);
        hinge.y = tip.y = 0.0f;

        const glm::vec3 leafVec = tip - hinge;
        const float mag2 = glm::length2(leafVec);
        const float t = mag2 > 0.0f ? glm::clamp(glm::dot(otherPos - hinge, leafVec) / mag2, 0.0f, 1.0f) : 0.0f;
        const glm::vec3 closestPoint = hinge + t * leafVec;

        if (glm::length2(otherPos - closestPoint) <= 0.1f) {
            ofLogVerbose("DoubleDoor") << "Colliding with " << (right ? "right" : "left") << " leaf";
            return true;
        }
    }
    return false;
}
