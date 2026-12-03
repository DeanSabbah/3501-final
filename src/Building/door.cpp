#include "Building/door.h"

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

    ofLogVerbose("Door") << "Door setup complete";
}

void Door::draw() const {
    doorTexture.bind();
    doorMesh.draw();
    doorTexture.unbind();
}

void Door::update(float deltaTime) {
    constexpr float OPEN_ANGLE_DEGREES = 105.0f;

    currentAngle += (-1 + open * 2) * fmin(OPEN_ANGLE_DEGREES * open - currentAngle * (-1 + open * 2), swingSpeed * deltaTime);;

    setOrientation(glm::angleAxis(glm::radians(currentAngle), glm::vec3(0.0f, 1.0f, 0.0f)));
}

// TODO: Implement door opening and closing animations
// NOTE: Maybe doors should be closable even when locked (like school doors)
void Door::setOpen(bool _open) {
    if(!locked) {
        open = _open;
    }
}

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

    // Define two triangles for the rectangle
    doorMesh.addTriangle(0, 1, 2); // First triangle
    doorMesh.addTriangle(1, 3, 2); // Second triangle
}