#include "Building/room.h"

Room::Room(const Player& _player, bool window, float _width, float _length, glm::vec2 _position) : player(_player), width(_width), length(_length), position(_position) {
    ofLogNotice("Room") << "Creating room at position: " << position.x << ", " << position.y;
    // Door ofset will be handled by door class
    mainDoor = new Door();
    mainDoor->setParent(*this);
    mainDoor->setPosition(width/2 - mainDoor->getWidth()/2, 0.0f, 0.0f); // Centered on front wall

    generateQuads(window);
    setPosition(position.x, 0.0f, position.y);
}

Room::~Room() {
    delete mainDoor;
}

void Room::generateQuads(bool window) {
    floorMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    ceilingMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    wallMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    // Floor mesh
    float floorRepeatU = width / std::max(1.0f, static_cast<float>(floorTexture.getWidth()));
    float floorRepeatV = length / std::max(1.0f, static_cast<float>(floorTexture.getHeight()));

    floorMesh.addVertex(glm::vec3(0, 0.0f, 0));
    floorMesh.addVertex(glm::vec3(width, 0.0f, 0));
    floorMesh.addVertex(glm::vec3(width, 0.0f, length));
    floorMesh.addVertex(glm::vec3(0, 0.0f, length));

    floorMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    floorMesh.addTexCoord(glm::vec2(floorRepeatU, 0.0f));
    floorMesh.addTexCoord(glm::vec2(floorRepeatU, floorRepeatV));
    floorMesh.addTexCoord(glm::vec2(0.0f, floorRepeatV));

    floorMesh.addTriangle(0, 1, 2);
    floorMesh.addTriangle(0, 2, 3);

    // Ceiling mesh
    float ceilingRepeatU = width / std::max(1.0f, static_cast<float>(ceilingTexture.getWidth()));
    float ceilingRepeatV = length / std::max(1.0f, static_cast<float>(ceilingTexture.getHeight()));

    ceilingMesh.addVertex(glm::vec3(0, height, 0));
    ceilingMesh.addVertex(glm::vec3(width, height, 0));
    ceilingMesh.addVertex(glm::vec3(width, height, length));
    ceilingMesh.addVertex(glm::vec3(0, height, length));

    ceilingMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    ceilingMesh.addTexCoord(glm::vec2(ceilingRepeatU, 0.0f));
    ceilingMesh.addTexCoord(glm::vec2(ceilingRepeatU, ceilingRepeatV));
    ceilingMesh.addTexCoord(glm::vec2(0.0f, ceilingRepeatV));

    ceilingMesh.addTriangle(0, 1, 2);
    ceilingMesh.addTriangle(0, 2, 3);

    // Wall meshes
    const float wallTextureWidth = std::max(1.0f, static_cast<float>(wallTexture.getWidth()));
    const float wallTextureHeight = std::max(1.0f, static_cast<float>(wallTexture.getHeight()));

    for (int i = 0; i < 4; ++i) {
        glm::vec3 v1, v2, v3, v4;
        glm::vec3 w1, w2, w3, w4;
        float wallWorldWidth;

        switch (i) {
            case FRONT_WALL: // Front wall
                ofLogVerbose("Room") << "Front wall spans: " << 0 << ", " << 0 << " to " << width << ", " << 0;
                v1 = glm::vec3(0,         0.0f,   0); // Bottom left
                v2 = glm::vec3(width, 0.0f, 0); // Bottom right
                v3 = glm::vec3(0,         height, 0); // Top left
                v4 = glm::vec3(+ width, height, 0); // Top right

                w1 = glm::vec3(width/2 + mainDoor->getWidth()/2, 0, 0); // Bottom left
                w2 = glm::vec3(width/2 - mainDoor->getWidth()/2, 0, 0); // Bottom right
                w3 = glm::vec3(width/2 + mainDoor->getWidth()/2, mainDoor->getHeight(), 0); // Top left
                w4 = glm::vec3(width/2 - mainDoor->getWidth()/2, mainDoor->getHeight(), 0); // Top right

                wallWorldWidth = width;
                break;
            case RIGHT_WALL: // Right wall
                ofLogVerbose("Room") << "Right wall spans: " << width << ", " << 0 << " to " << width << ", " << length;
                v1 = glm::vec3(width, 0.0f,   0);
                v2 = glm::vec3(width, 0.0f,   length);
                v3 = glm::vec3(width, height, 0);
                v4 = glm::vec3(width, height, length);
                wallWorldWidth = length;
                break;
            case BACK_WALL: // Back wall
                ofLogVerbose("Room") << "Back wall spans: " << 0 << ", " << length << " to " << width << ", " << length;
                v1 = glm::vec3(width, 0.0f,   length);
                v2 = glm::vec3(0,     0.0f,   length);
                v3 = glm::vec3(width, height, length);
                v4 = glm::vec3(0,     height, length);

                if(window) {
                    const float windowWidth = 3.0f, windowHeight = 2.0f; // 2x1.5 seem fine to me.
                    const float windowBottom = 1.5f;

                    // Create a window in the back wall
                    w1 = glm::vec3(width/2 + windowWidth/2, windowBottom, length); // Bottom left
                    w2 = glm::vec3(width/2 - windowWidth/2, windowBottom, length); // Bottom right
                    w3 = glm::vec3(width/2 + windowWidth/2, windowBottom + windowHeight, length); // Top left
                    w4 = glm::vec3(width/2 - windowWidth/2, windowBottom + windowHeight, length); // Top right
                }

                wallWorldWidth = width;
                break;
            case LEFT_WALL: // Left wall
                ofLogVerbose("Room") << "Left wall spans: " << 0 << ", " << length << " to " << 0 << ", " << 0;
                v1 = glm::vec3(0, 0.0f,   length);
                v2 = glm::vec3(0, 0.0f,   0);
                v3 = glm::vec3(0, height, length);
                v4 = glm::vec3(0, height, 0);
                wallWorldWidth = length;
                break;
            default:
                ofLogError() << "Invalid wall index: " << i;
                continue;
        }

        const int baseIndex = wallMesh.getNumVertices();
        const float repeatU = wallWorldWidth / wallTextureWidth;
        const float repeatV = height / wallTextureHeight;

        wallMesh.addVertex(v1); // i = 0
        wallMesh.addVertex(v2); // i = 1
        wallMesh.addVertex(v3); // i = 2
        wallMesh.addVertex(v4); // i = 3

        wallMesh.addTexCoord(glm::vec2(0.0f, repeatV));
        wallMesh.addTexCoord(glm::vec2(repeatU, repeatV));
        wallMesh.addTexCoord(glm::vec2(repeatU, 0.0f));
        wallMesh.addTexCoord(glm::vec2(0.0f, 0.0f));

        if((window && i == BACK_WALL)) {
            wallMesh.addVertex(w1); // i = 4
            wallMesh.addVertex(w2); // i = 5
            wallMesh.addVertex(w3); // i = 6
            wallMesh.addVertex(w4); // i = 7

            // I have a drawing with all of these mapped out 😭
            wallMesh.addTriangle(0 + baseIndex, 1 + baseIndex, 4 + baseIndex);
            wallMesh.addTriangle(1 + baseIndex, 3 + baseIndex, 5 + baseIndex);
            wallMesh.addTriangle(2 + baseIndex, 0 + baseIndex, 6 + baseIndex);
            wallMesh.addTriangle(3 + baseIndex, 2 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(4 + baseIndex, 0 + baseIndex, 6 + baseIndex);
            wallMesh.addTriangle(5 + baseIndex, 1 + baseIndex, 4 + baseIndex);
            wallMesh.addTriangle(6 + baseIndex, 2 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(7 + baseIndex, 3 + baseIndex, 5 + baseIndex);
        } else if(i == FRONT_WALL) {
            wallMesh.addVertex(w1); // i = 4
            wallMesh.addVertex(w2); // i = 5
            wallMesh.addVertex(w3); // i = 6
            wallMesh.addVertex(w4); // i = 7

            wallMesh.addTriangle(0 + baseIndex, 2 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(1 + baseIndex, 3 + baseIndex, 6 + baseIndex);
            wallMesh.addTriangle(2 + baseIndex, 3 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(3 + baseIndex, 1 + baseIndex, 6 + baseIndex);
            wallMesh.addTriangle(0 + baseIndex, 5 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(3 + baseIndex, 6 + baseIndex, 7 + baseIndex);
            wallMesh.addTriangle(1 + baseIndex, 6 + baseIndex, 4 + baseIndex);
        } else {
            wallMesh.addTriangle(baseIndex, baseIndex + 1, baseIndex + 3);
            wallMesh.addTriangle(baseIndex, baseIndex + 2, baseIndex + 3);
        }
    }

    floorTexture.getTexture().setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.getTexture().setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.getTexture().setTextureWrap(GL_REPEAT, GL_REPEAT);
}

void Room::update(float deltaTime) {
    mainDoor->update(deltaTime);
}

void Room::draw() const {
    floorTexture.bind();
    floorMesh.draw();
    floorTexture.unbind();

    ceilingTexture.bind();
    ceilingMesh.draw();
    ceilingTexture.unbind();

    wallTexture.bind();
    wallMesh.draw();
    wallTexture.unbind();

    // mainDoor->draw();
}

bool Room::isInside(const ofNode& other) const {
    glm::vec3 otherPos = other.getGlobalPosition();
    // No need to test y, player can't move vertically
    // Checks are exclusive (can't be in the wall)
    return (getPosition().x < otherPos.x && otherPos.x < getPosition().x + width &&
            getPosition().z < otherPos.z && otherPos.z < getPosition().z + length);
}

bool Room::isColliding(const glm::vec3& other) const {
    const glm::vec3 origin = getPosition();
    const float left = origin.x;
    const float right = origin.x + width;
    const float front = origin.z;
    const float back = origin.z + length;
    
    const float padding = 1.3f;

    // Side and back walls are always solid.
    if (other.x <= left + padding && other.x >= left - padding && other.z >= front && other.z <= back) {
        ofLogVerbose("Room") << "Collision with left wall at position: " << other.x << ", " << other.z;
        return true;
    }
    if (other.x >= right - padding && other.x <= right + padding && other.z >= front && other.z <= back) {
        ofLogVerbose("Room") << "Collision with right wall at position: " << other.x << ", " << other.z;
        return true;
    }
    if (other.z >= back - padding && other.z <= back + padding && other.x >= left && other.x <= right) {
        ofLogVerbose("Room") << "Collision with back wall at position: " << other.x << ", " << other.z;
        return true;
    }

    // Front wall has a door opening when the door is open.
    if (other.z <= front + padding && other.z >= front - padding && other.x >= left && other.x <= right) {        
        ofLogVerbose("Room") << "Collision with front wall at position: " << other.x << ", " << other.z;

        if (!isDoorOpen()) return true;

        const float doorLeft = mainDoor->getGlobalPosition().x;
        const float doorRight = doorLeft + mainDoor->getWidth();
        const bool inDoorOpening = (other.x >= doorLeft && other.x <= doorRight);

        return !inDoorOpening;
    }

    return false;
 }