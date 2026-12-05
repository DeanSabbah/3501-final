#include "Building/door.h"
#include "utils/gameClock.h"
#include <limits>

Door::Door(float _height, float _width) : height(_height), width(_width) {
    generateDoorMesh();
    setup();
}

Door::Door() : Door(DEFAULT_DOOR_HEIGHT, DEFAULT_DOOR_WIDTH) {
    // Default constructor
}

void Door::setup() {
    ofLogNotice("Door") << "Setting up door at position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;

    if(!doorTexture.load("textures/Rooms/door_tex.jpeg")) {
        ofLogError("Door") << "Failed to load door texture";
    } else {
        ofLogVerbose("Door") << "Door texture loaded successfully";
    }

    if(!doorOpenSound.load("Sound/Door/freesound_community-doorlatch-83073.mp3")) {
        ofLogError("Door") << "Failed to load door open sound";
    } else {
        ofLogVerbose("Door") << "Door open sound loaded successfully";
    }
    if(!doorCloseSound.load("Sound/Door/dragon-studio-door-close-effect-382710.mp3")) {
        ofLogError("Door") << "Failed to load door close sound";
    } else {
        ofLogVerbose("Door") << "Door close sound loaded successfully";
        doorCloseSound.setVolume(0.75f);
    }
    if(!doorSwingSound.load("Sound/Door/universfield-creaking-door-03-487855.mp3")) {
        ofLogError("Door") << "Failed to load door swing sound";
    } else {
        ofLogVerbose("Door") << "Door swing sound loaded successfully";
        doorSwingSound.setVolume(0.6f);
    }
    if(!doorLockedSound.load("Sound/Door/freesound_community-trying-to-open-a-locked-door-trimmed.mp3")) {
        ofLogError("Door") << "Failed to load door locked sound";
    } else {
        ofLogVerbose("Door") << "Door locked sound loaded successfully";
        doorLockedSound.setVolume(0.3f);
    }

    ofLogVerbose("Door") << "Door setup complete";
}

void Door::draw() const {
    doorTexture.bind();
    
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    
    doorMesh.draw();
    
    ofPopMatrix();

    doorTexture.unbind();
}

void Door::update(float deltaTime) {
    constexpr float OPEN_ANGLE_DEGREES = 105.0f;

    // Opens outwards
    // currentAngle += (-1 + open * 2) * fmin(OPEN_ANGLE_DEGREES * open - currentAngle * (-1 + open * 2), swingSpeed * deltaTime);
    // Open inwards
    if(GameClock::time - (swingTimer + swingSpeed) >= 0.1f) {
        swingTimer = std::numeric_limits<float>::max();
        if(!open) {
            doorCloseSound.play();
        }
    }

    currentAngle += (1 - open * 2) * fmin(OPEN_ANGLE_DEGREES * (open) - currentAngle * (1 - open * 2), swingSpeed * OPEN_ANGLE_DEGREES * deltaTime);

    setOrientation(glm::angleAxis(glm::radians(currentAngle), glm::vec3(0.0f, 1.0f, 0.0f)));
}

// NOTE: Maybe doors should be closable even when locked (like school doors)
void Door::setOpen(bool _open) {
    if(!locked && open != _open) {
        if(doorSwingSound.isPlaying()) {
            doorSwingSound.stop();
        }
        open = _open;
        if(open) {
            doorOpenSound.play();
        }
        doorSwingSound.play();
        swingTimer = GameClock::time;
    } else if(locked) {
        if(GameClock::time - lastLockAttemptTime >= lockCooldown) {
            doorLockedSound.play();
            lastLockAttemptTime = GameClock::time;
        }
    }
}

// TODO: Add volume to door. Paper thin looks ugly, but not a priority
void Door::generateDoorMesh() {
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

bool Door::isColliding(const glm::vec3& other) const {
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