#include "Building/door.h"

// NOTE: Maybe doors should be closable even when locked (like school doors)
void Door::setOpen(bool _open) {

    if(!locked && open != _open) {
        open = _open;
        if(doorSwingSound.isPlaying()) {
            float lastSwing = ofClamp(GameClock::time - swingTimer, 0.001, doorSwingSound.getDuration());
            doorSwingSound.setPosition(1 -  lastSwing/doorSwingSound.getDuration());
            if(open) {
                soundQueue.pop_back();
            } else soundQueue.push_back(&doorCloseSound);
        } else {
            soundQueue.push_back(&doorSwingSound);
            if(_open) {
               soundQueue.push_front(&doorOpenSound);
            } else {
                soundQueue.push_back(&doorCloseSound);
            }
        }
        swingTimer = GameClock::time;
    } else if(locked) {
        if(GameClock::time - lastLockAttemptTime >= lockCooldown) {
            soundQueue.push_back(&doorLockedSound);
            lastLockAttemptTime = GameClock::time;
        }
    }
}

/* ----------------------------------- Single Door ----------------------------------- */

SingleDoor::SingleDoor(float _height, float _width) : Door(_height, _width) {
    generateDoorMesh();
    setup();
}

SingleDoor::SingleDoor() : SingleDoor(DEFAULT_DOOR_HEIGHT, DEFAULT_DOOR_WIDTH) {
    // Default constructor
}

void SingleDoor::draw() const {
    doorTexture.bind();
    
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    
    doorMesh.draw();
    
    ofPopMatrix();

    doorTexture.unbind();
}

void SingleDoor::update(float deltaTime) {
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

    // Opens outwards
    // currentAngle += (-1 + open * 2) * fmin(OPEN_ANGLE_DEGREES * open - currentAngle * (-1 + open * 2), swingSpeed * deltaTime);
    // Open inwards
    if(GameClock::time - (swingTimer + swingSpeed) >= 0.01f) {
        swingTimer = std::numeric_limits<float>::max();
        if(locked) soundQueue.push_back(&lockSound);
    }

    currentAngle += (1 - open * 2) * fmin(OPEN_ANGLE_DEGREES * (open) - currentAngle * (1 - open * 2), swingSpeed * OPEN_ANGLE_DEGREES * deltaTime);

    setOrientation(glm::angleAxis(glm::radians(currentAngle), glm::vec3(0.0f, 1.0f, 0.0f)));
}

// TODO: Add volume to door. Paper thin looks ugly, but not a priority
void SingleDoor::generateDoorMesh() {
    doorMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    // Define the four corners of the door
    glm::vec3 bottomLeft(0.0f, 0.0f, 0.0f);
    glm::vec3 bottomRight(width, 0.0f, 0.0f);
    glm::vec3 topLeft(0.0f, height, 0.0f);
    glm::vec3 topRight(width, height, 0.0f);

    // Add vertices to the mesh
    doorMesh.addVertex(bottomLeft);
    doorMesh.addVertex(bottomRight);
    doorMesh.addVertex(topLeft);
    doorMesh.addVertex(topRight);

    // Add texture coordinates
    doorMesh.addTexCoord(glm::vec2(0.0f, 1.0f));
    doorMesh.addTexCoord(glm::vec2(1.0f, 1.0f));
    doorMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    doorMesh.addTexCoord(glm::vec2(1.0f, 0.0f));

    // Normals (door lies in the XY plane, facing +z)
    for (int i = 0; i < 4; i++) {
        doorMesh.addNormal(glm::vec3(0.0f, 0.0f, 1.0f));
    }

    // Define two triangles for the rectangle
    doorMesh.addTriangle(0, 1, 2); // First triangle
    doorMesh.addTriangle(1, 3, 2); // Second triangle
}

bool SingleDoor::isColliding(const glm::vec3& other) const {
    glm::vec3 otherPos = glm::vec3(other.x, 0.0f, other.z); // Ignore y-axis for collision detection
    glm::vec3 rightPos = getGlobalPosition() + getGlobalOrientation() * glm::vec3(width, 0, 0);
    glm::vec3 doorVec = rightPos - getGlobalPosition();

    ofLogVerbose("Door") << "Door spans: " << getGlobalPosition().x << ", " << getGlobalPosition().z << " to " << (getGlobalPosition() + doorVec).x << ", " << (getGlobalPosition() + doorVec).z;

    float mag = glm::length(doorVec);
    doorVec = glm::normalize(doorVec);

    float t = glm::dot(otherPos - getGlobalPosition(), doorVec);
    t = glm::clamp(t, 0.0f, mag);

    glm::vec3 closestPoint = getGlobalPosition() + t * doorVec;

    bool isColliding = glm::length2(otherPos - closestPoint) <= 0.1;
    
    ofLogVerbose("Door") << "Is colliding with door?  " << isColliding << " (length squared: " << glm::length2(otherPos - closestPoint) << ")";
    return isColliding;
}