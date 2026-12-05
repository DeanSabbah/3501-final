#include "Building/room.h"

Room::Room(const Player& _player, bool _window, float _width, float _length, glm::vec2 _position) : width(_width), length(_length), position(_position), window(_window), player(_player) {
    setup();
}

Room::~Room() {
    for (Door* door : doors) {
        delete door;
    }
    doors.clear();
}

void Room::setup() {
    ofLogNotice("Room") << "Creating room at position: " << position.x << ", " << position.y;
    
    mainDoor = new Door();
    mainDoor->setParent(*this);
    mainDoor->setPosition(width/2 - mainDoor->getWidth()/2, 0.0f, 0.0f); // Centered on front wall

    doors.push_back(mainDoor);

    setPosition(position.x, 0.0f, position.y);
}

// TODO: Add volume to wall. Paper thin looks ugly, but not a priority
void Room::generateQuads(bool window) {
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
                if (window) {
                    const float windowWidth = 3.0f, windowHeight = 2.0f, windowBottom = 1.0f;
                    opening = { width / 2 - windowWidth / 2,
                                width / 2 + windowWidth / 2,
                                windowBottom, windowBottom + windowHeight };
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

void Room::update(float deltaTime) {
    mainDoor->update(deltaTime);
}

void Room::draw() const {
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    floorTexture.bind();
    floorMesh.draw();
    floorTexture.unbind();

    ceilingTexture.bind();
    ceilingMesh.draw();
    ceilingTexture.unbind();

    wallTexture.bind();
    wallMesh.draw();
    wallTexture.unbind();
    ofPopMatrix();

    // mainDoor->draw();
}

bool Room::isInside(const ofNode& other) const {
    glm::vec3 otherPos = other.getGlobalPosition();
    // No need to test y, player can't move vertically
    // Checks are exclusive (can't be in the wall)
    return (getPosition().x < otherPos.x && otherPos.x < getPosition().x + width &&
            getPosition().z < otherPos.z && otherPos.z < getPosition().z + length);
}

bool Room::isColliding(const glm::vec3& other, glm::vec3* normal) const {
    const glm::vec3 origin = getPosition();
    const float left = origin.x;
    const float right = origin.x + width;
    const float front = origin.z;
    const float back = origin.z + length;

    const float padding = 1.3f; // To stop lantern from clipping through walls

    const bool nearLeftWall =
        (other.x >= left - padding && other.x <= left + padding) &&
        (other.z >= front - padding && other.z <= back + padding);
    const bool nearRightWall =
        (other.x >= right - padding && other.x <= right + padding) &&
        (other.z >= front - padding && other.z <= back + padding);
    const bool nearBackWall =
        (other.z >= back - padding && other.z <= back + padding) &&
        (other.x >= left - padding && other.x <= right + padding);
    const bool nearDoor = (length2(glm::vec3(other.x, 0.0f, other.z) - mainDoor->getGlobalPosition()) < mainDoor->getWidth() * mainDoor->getWidth() ? mainDoor->isColliding(other) : false);
    const bool doorIsOpen = mainDoor->isOpen();
    const float doorwayLeft = mainDoor->getGlobalPosition().x;
    const float doorwayRight = doorwayLeft + mainDoor->getWidth();
    const bool inDoorwaySpan = (other.x >= doorwayLeft && other.x <= doorwayRight);

    // Front wall is solid when the door is closed.
    // When open, only the doorway span is passable; the swinging door still uses nearDoor.
    bool nearFrontWall = false;
    if ((other.z >= front - padding && other.z <= front + padding) &&
        (other.x >= left - padding && other.x <= right + padding)) {
        if (!doorIsOpen) {
            nearFrontWall = true;
        } else {
            nearFrontWall = !inDoorwaySpan;
        }
    }

    ofLogVerbose("Room") << "Collision check:"
                        << "\n    nearLeftWall=" << nearLeftWall
                        << "\n    nearRightWall=" << nearRightWall
                        << "\n    nearBackWall=" << nearBackWall
                        << "\n    nearFrontWall=" << nearFrontWall
                        << "\n    nearDoor=" << nearDoor;

    if (!(nearLeftWall || nearRightWall || nearBackWall || nearFrontWall || nearDoor)) {
        return false;
    }

    if (normal) {
        glm::vec3 combined(0.0f);
        if (nearLeftWall) combined += glm::vec3(1.0f, 0.0f, 0.0f);
        if (nearRightWall) combined += glm::vec3(-1.0f, 0.0f, 0.0f);
        if (nearBackWall) combined += glm::vec3(0.0f, 0.0f, -1.0f);
        if (nearFrontWall) combined += glm::vec3(0.0f, 0.0f, 1.0f);

        if (glm::length2(combined) > 0.0f) {
            *normal = glm::normalize(combined);
        } else {
            *normal = glm::vec3(0.0f);
        }
    }

    return true;
 }