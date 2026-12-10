#include "Building/room.h"

Hallway::Hallway(const Player& _player, float _width, float _length, glm::vec2 _position) : Room(_player, false, _width, _length, _position) {
    setup();
}

Hallway::Hallway(const Player& _player, glm::vec2 _position) : Hallway(_player, DEFAULT_ROOM_WIDTH * 0.5, DEFAULT_ROOM_LENGTH * 2, _position) {}

void Hallway::setup() {
    ofLogNotice("Hallway") << "Setting up Hallway at position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/Hallway/Horror_Wall_06-512x512.png");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Hallway/Horror_Floor_13-512x512.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/Hallway/Horror_Stone_13-512x512.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);

    generateQuads();

    if(!lightShader.load("shaders/Rooms/Hallway/light")) {
        ofLogError("Hallway") << "Failed to load light shader";
    } else {
        ofLogNotice("Hallway") << "Light Shader loaded";
    }

    // Main Hallway has no doors, doors are owned by rooms
    if (mainDoor) {
        removeObject(mainDoor);
        delete mainDoor;
    }
    mainDoor = nullptr;
    doors = {};
    ofLogVerbose("Hallway") << "Hallway done setting up";
}

void Hallway::draw() const {
    lightShader.begin();
    setLightUniforms();

    Room::draw();

    lightShader.end();
}

void Hallway::generateQuads() {
    floorMesh.clear();
    ceilingMesh.clear();
    wallMesh.clear();

    floorMesh.setMode(OF_PRIMITIVE_TRIANGLES);
    ceilingMesh.setMode(OF_PRIMITIVE_TRIANGLES);
    wallMesh.setMode(OF_PRIMITIVE_TRIANGLES);

    const int res = std::max(1, resolution);
    auto cellsFor = [res](float span) { return std::max(1, static_cast<int>(std::ceil(span * res))); };

    // ------------------------------------------------- Floor and ceiling -------------------------------------------------
    const auto xs = GridHelper::buildAxis(width,  cellsFor(width));
    const auto zs = GridHelper::buildAxis(length, cellsFor(length));

    const float floorU = width  / tileSize, floorV = length / tileSize;

    GridHelper::addGrid(floorMesh,   glm::vec3(0, 0,      0), {1,0,0}, {0,0,1}, { 0, 1, 0},
            xs, zs, glm::vec2(floorU, floorV), false);
    GridHelper::addGrid(ceilingMesh, glm::vec3(0, height, 0), {1,0,0}, {0,0,1}, { 0,-1, 0},
            xs, zs, glm::vec2(floorU, floorV), false);
    // ----------------------------------------------------------- Walls -----------------------------------------------------------
    const glm::vec3 up(0, 1, 0);

    for (int i = 0; i < 4; ++i) {
        glm::vec3 origin, dir;   // origin = bottom-left corner as seen from inside the room
        float span;
        float cutStart = 0.0f;
        // Smaller rooms to account for entryway
        float rightRoomSize = DEFAULT_ROOM_LENGTH - 2.5;

        std::vector<Opening> openings;

        // Hardcoding cuts :(
        switch (i) {
            // Funilly enough, the front wall will be the only one without a doorway for this room
            case FRONT_WALL:
                ofLogVerbose("Room") << "Front wall spans: 0, 0 to " << width << ", 0";
                origin = glm::vec3(0, 0, 0);
                dir    = glm::vec3(1, 0, 0);
                span   = width;
                break;
            case RIGHT_WALL:
                ofLogVerbose("Room") << "Right wall spans: " << width << ", 0 to " << width << ", " << length;
                origin = glm::vec3(width, 0, 0);
                dir    = glm::vec3(0, 0, 1);
                span   = length;

                // Entryway cut
                openings.push_back({cutStart + 2.5f - DEFAULT_DOOR_WIDTH/2, cutStart + 2.5f + DEFAULT_DOOR_WIDTH/2, 0, DEFAULT_DOOR_HEIGHT});
                cutStart += 5;
                // Crying Room cut
                openings.push_back({cutStart + rightRoomSize/2 - DEFAULT_DOOR_WIDTH/2, cutStart + rightRoomSize/2 + DEFAULT_DOOR_WIDTH/2, 0, DEFAULT_DOOR_HEIGHT});
                cutStart += rightRoomSize;
                // Angry Sleeper Room cut
                openings.push_back({cutStart + rightRoomSize/2 - DEFAULT_DOOR_WIDTH/2, cutStart + rightRoomSize/2 + DEFAULT_DOOR_WIDTH/2, 0, DEFAULT_DOOR_HEIGHT});
                break;
            case BACK_WALL:
                ofLogVerbose("Room") << "Back wall spans: 0, " << length << " to " << width << ", " << length;
                origin = glm::vec3(width, 0, length);
                dir    = glm::vec3(-1, 0, 0);
                span   = width;
                
                openings.push_back({0.5, 4.5, 0, DEFAULT_DOOR_HEIGHT});
                break;
            case LEFT_WALL:
                ofLogVerbose("Room") << "Left wall spans: 0, " << length << " to 0, 0";
                origin = glm::vec3(0, 0, length);
                dir    = glm::vec3(0, 0, -1);
                span   = length;


                // Bri'ish Room cut
                openings.push_back({cutStart + DEFAULT_ROOM_WIDTH/2 - DEFAULT_DOOR_WIDTH/2, cutStart + DEFAULT_ROOM_WIDTH/2 + DEFAULT_DOOR_WIDTH/2, 0, DEFAULT_DOOR_HEIGHT});
                cutStart += DEFAULT_ROOM_WIDTH;
                // Lightning Room cut
                openings.push_back({cutStart + DEFAULT_ROOM_WIDTH/2 - DEFAULT_DOOR_WIDTH/2, cutStart + DEFAULT_ROOM_WIDTH/2 + DEFAULT_DOOR_WIDTH/2, 0, DEFAULT_DOOR_HEIGHT});
                break;
            default:
                ofLogError() << "Invalid wall index: " << i;
                continue;
        }

        wallOpenings[i] = openings; // Kept for collision checks

        const auto us = GridHelper::buildUAxis(span,   cellsFor(span),   openings);
        const auto vs = GridHelper::buildVAxis(height, cellsFor(height), openings);

        const glm::vec3 wallNormal = glm::normalize(glm::cross(dir, up));

       const glm::vec2 uvMax(span / tileSize, height / tileSize);

        ofLogVerbose("Room") << "Wall " << i << " grid: " << us.size() << " x " << vs.size();

        GridHelper::addGrid(wallMesh, origin, dir, up, wallNormal, us, vs, uvMax, true, openings);
    }
}