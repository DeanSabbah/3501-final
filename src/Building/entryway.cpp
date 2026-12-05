#include "Building/room.h"

Entryway::Entryway(const Player& _player, float _width, float _length, glm::vec2 _position) : Room(_player, false, _width, _length, _position) {
    setup();
}

Entryway::Entryway(const Player& _player, glm::vec2 _position) : Entryway(_player, 5.0f, DEFAULT_ROOM_LENGTH, _position) {}


void Entryway::setup() {
    ofLogNotice("Entryway") << "Setting up Entryway at position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/Entryway/Horror_Wall_06-512x512.png");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Entryway/Horror_Floor_13-512x512.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/Entryway/Horror_Stone_13-512x512.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    
    mainDoor->unlock();

    entryDoor = new Door();
    entryDoor->setParent(*this);
    entryDoor->setPosition(width/2 - entryDoor->getWidth()/2, 0.0f, length); // Centered on back wall
    entryDoor->setOrientation(glm::angleAxis(glm::radians(180.0f), glm::vec3(0, 1, 0))); // Rotate to face the player
    entryDoor->lock();

    doors.push_back(entryDoor);

    generateQuads(false);

    ofLogVerbose("Entryway") << "Entryway done setting up";
}

// TODO: Add volume to wall. Paper thin looks ugly, but not a priority
// Special case for entryway: back wall and front wall have doors
void Entryway::generateQuads(bool window) {
    floorMesh.clear();
    ceilingMesh.clear();
    wallMesh.clear();

    floorMesh.setMode(OF_PRIMITIVE_TRIANGLES);
    ceilingMesh.setMode(OF_PRIMITIVE_TRIANGLES);
    wallMesh.setMode(OF_PRIMITIVE_TRIANGLES);

    const int res = std::max(1, resolution);
    auto cellsFor = [res](float span) { return std::max(1, static_cast<int>(std::ceil(span * res))); };

    // ---- Floor & ceiling -------------------------------------------------
    const auto xs = GridHelper::buildAxis(width,  cellsFor(width));
    const auto zs = GridHelper::buildAxis(length, cellsFor(length));

    const float floorU = width  / tileSize, floorV = length / tileSize;

    GridHelper::addGrid(floorMesh,   glm::vec3(0, 0,      0), {1,0,0}, {0,0,1}, { 0, 1, 0},
            xs, zs, glm::vec2(floorU, floorV), false);
    GridHelper::addGrid(ceilingMesh, glm::vec3(0, height, 0), {1,0,0}, {0,0,1}, { 0,-1, 0},
            xs, zs, glm::vec2(floorU, floorV), false);
    // ---- Walls -----------------------------------------------------------
    const glm::vec3 up(0, 1, 0);

    for (int i = 0; i < 4; ++i) {
        glm::vec3 origin, dir;   // origin = bottom-left corner as seen from inside the room
        float span;
        Opening opening{};
        bool hasOpening = false;

        switch (i) {
            case FRONT_WALL:
                ofLogVerbose("Room") << "Front wall spans: 0, 0 to " << width << ", 0";
                origin = glm::vec3(0, 0, 0);
                dir    = glm::vec3(1, 0, 0);
                span   = width;
                if (mainDoor) {
                    opening = { width / 2 - mainDoor->getWidth() / 2,
                                width / 2 + mainDoor->getWidth() / 2,
                                0.0f, mainDoor->getHeight() };
                    hasOpening = true;
                }
                break;
            case RIGHT_WALL:
                ofLogVerbose("Room") << "Right wall spans: " << width << ", 0 to " << width << ", " << length;
                origin = glm::vec3(width, 0, 0);
                dir    = glm::vec3(0, 0, 1);
                span   = length;
                break;
            case BACK_WALL:
                ofLogVerbose("Room") << "Back wall spans: 0, " << length << " to " << width << ", " << length;
                origin = glm::vec3(width, 0, length);
                dir    = glm::vec3(-1, 0, 0);
                span   = width;
                if (entryDoor) {
                    opening = { width / 2 - mainDoor->getWidth() / 2,
                                width / 2 + mainDoor->getWidth() / 2,
                                0.0f, mainDoor->getHeight() };
                    hasOpening = true;
                }
                break;
            case LEFT_WALL:
                ofLogVerbose("Room") << "Left wall spans: 0, " << length << " to 0, 0";
                origin = glm::vec3(0, 0, length);
                dir    = glm::vec3(0, 0, -1);
                span   = length;
                break;
            default:
                ofLogError() << "Invalid wall index: " << i;
                continue;
        }

        const auto us = hasOpening ? GridHelper::buildAxis(span,   cellsFor(span),   { opening.u0, opening.u1 })
                                   : GridHelper::buildAxis(span,   cellsFor(span));
        const auto vs = hasOpening ? GridHelper::buildAxis(height, cellsFor(height), { opening.y0, opening.y1 })
                                   : GridHelper::buildAxis(height, cellsFor(height));

        const glm::vec3 wallNormal = glm::normalize(glm::cross(dir, up));

       const glm::vec2 uvMax(span / tileSize, height / tileSize);

        ofLogVerbose("Room") << "Wall " << i << " grid: " << us.size() << " x " << vs.size();

        GridHelper::addGrid(wallMesh, origin, dir, up, wallNormal, us, vs, uvMax, true, hasOpening ? &opening : nullptr);
    }
}

void Entryway::draw() const {
    // entryDoor->draw();
    Room::draw();
}

void Entryway::update(float deltaTime) {
    entryDoor->update(deltaTime);
    Room::update(deltaTime);
}