#include "Building/room.h"

std::function<void (ActionItem*, const glm::vec3&)> Room::testAction;

Room::Room(const Player& _player, bool _window, float _width, float _length, glm::vec2 _position) : position(_position), width(_width), length(_length), window(_window), player(_player) {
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
    
    // NOTE: If we want no door or a double door, we will need to delete this door object :(
    mainDoor = new SingleDoor();
    mainDoor->setParent(*this);
    mainDoor->setPosition(width/2 - mainDoor->getWidth()/2, 0.0f, 0.0f); // Centered on front wall

    doors.push_back(mainDoor);
    addObject(mainDoor);

    setPosition(position.x, 0.0f, position.y);
}

// TODO: Add volume to wall. Paper thin looks ugly, but not a priority
void Room::generateQuads() {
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
        std::vector<Opening> openings;

        switch (i) {
            case FRONT_WALL:
                ofLogVerbose("Room") << "Front wall spans: 0, 0 to " << width << ", 0";
                origin = glm::vec3(0, 0, 0);
                dir    = glm::vec3(1, 0, 0);
                span   = width;
                if (mainDoor) {
                    openings.push_back({ width / 2 - mainDoor->getWidth() / 2,
                                width / 2 + mainDoor->getWidth() / 2,
                                0.0f, mainDoor->getHeight() });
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
                    openings.push_back({ width / 2 - windowWidth / 2,
                                width / 2 + windowWidth / 2,
                                windowBottom, windowBottom + windowHeight });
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


        wallOpenings[i] = openings; // Kept for collision checks

        const auto us = GridHelper::buildUAxis(span,   cellsFor(span),   openings);
        const auto vs = GridHelper::buildVAxis(height, cellsFor(height), openings);
        
        const glm::vec3 wallNormal = glm::normalize(glm::cross(dir, up));

        const glm::vec2 uvMax(span / tileSize, height / tileSize);

        ofLogVerbose("Room") << "Wall " << i << " grid: " << us.size() << " x " << vs.size();

        GridHelper::addGrid(wallMesh, origin, dir, up, wallNormal, us, vs, uvMax, true, openings);
    }
}

void Room::update(float deltaTime) {
    if(isInside(player)) visited = true;
    for(auto o : roomObjects) {
        o->update(deltaTime);
        if(auto a = dynamic_cast<ActionItem*>(o); a && testAction) {
            testAction(a, o->getActionPosition());
        }
    }
}

void Room::setLightUniforms() const {
	lightShader.setUniform1f("t", GameClock::time);
    lightShader.setUniform3f("lightPos", player.getFire().getGlobalPosition());
    lightShader.setUniform3f("viewPos", player.getGlobalPosition());
	lightShader.setUniform3f("lightColor", lightColor);
    lightShader.setUniform1f("lightRadius", 10.0f);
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

    for (auto o : roomObjects) o->draw();
}

glm::vec3 Room::toLocal(const glm::vec3& world) const {
    return glm::vec3(glm::inverse(getGlobalTransformMatrix()) * glm::vec4(world, 1.0f));
}

glm::vec3 Room::getCenter() const {
    return glm::vec3(getGlobalTransformMatrix() * glm::vec4(width / 2.0f, 0.0f, length / 2.0f, 1.0f));
}

bool Room::isInside(const ofNode& other) const {
    const glm::vec3 local = toLocal(other.getGlobalPosition());
    // No need to test y, player can't move vertically
    // Checks are exclusive (can't be in the wall)
    return (0.0f < local.x && local.x < width &&
            0.0f < local.z && local.z < length);
}

bool Room::isColliding(const glm::vec3& other, glm::vec3* normal) const {
    // Work in room-local space so any translation/rotation applied to the room is respected.
    const glm::vec3 local = toLocal(other);
    const float left = 0.0f;
    const float right = width;
    const float front = 0.0f;
    const float back = length;

    const float padding = 1.3f; // To stop lantern from clipping through walls

    // Near a wall unless passing through one of its cuts
    bool nearLeftWall =
        (local.x >= left - padding && local.x <= left + padding) &&
        (local.z >= front - padding && local.z <= back + padding) &&
        !isInOpening(LEFT_WALL, local);
    bool nearRightWall =
        (local.x >= right - padding && local.x <= right + padding) &&
        (local.z >= front - padding && local.z <= back + padding) &&
        !isInOpening(RIGHT_WALL, local);
    bool nearBackWall =
        (local.z >= back - padding && local.z <= back + padding) &&
        (local.x >= left - padding && local.x <= right + padding) &&
        !isInOpening(BACK_WALL, local);
    bool nearFrontWall =
        (local.z >= front - padding && local.z <= front + padding) &&
        (local.x >= left - padding && local.x <= right + padding) &&
        !isInOpening(FRONT_WALL, local);

    // The swinging door has its own collision, done in world space (some rooms, e.g. the hallway, have no main door)
    bool nearDoor = false;
    if (mainDoor) {
        const glm::vec3 flat(other.x, 0.0f, other.z);
        const glm::vec3 hinge = mainDoor->getGlobalPosition();
        const float doorWidth = mainDoor->getWidth();
        nearDoor = glm::length2(flat - glm::vec3(hinge.x, 0.0f, hinge.z)) < doorWidth * doorWidth &&
                   mainDoor->isColliding(other);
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

        // Back to world space
        combined = getGlobalOrientation() * combined;

        if (glm::length2(combined) > 0.0f) {
            *normal = glm::normalize(combined);
        } else {
            *normal = glm::vec3(0.0f);
        }
    }

    return true;
}

// The wall helpers below take room-local points
float Room::wallU(int wall, const glm::vec3& p) const {
    switch (wall) {
        case FRONT_WALL: return p.x;            // origin (0, 0, 0),          dir +x
        case RIGHT_WALL: return p.z;            // origin (width, 0, 0),      dir +z
        case BACK_WALL:  return width - p.x;    // origin (width, 0, length), dir -x
        case LEFT_WALL:  return length - p.z;   // origin (0, 0, length),     dir -z
        default:         return 0.0f;
    }
}

float Room::wallDistance(int wall, const glm::vec3& p) const {
    switch (wall) {
        case FRONT_WALL: return std::abs(p.z);
        case RIGHT_WALL: return std::abs(p.x - width);
        case BACK_WALL:  return std::abs(p.z - length);
        case LEFT_WALL:  return std::abs(p.x);
        default:         return std::numeric_limits<float>::max();
    }
}

bool Room::isOpeningBlocked(int wall, const Opening& opening) const {
    const float eps = 0.05f;
    for (const Door* door : doors) {
        if (!door || door->isOpen()) continue;

        // A closed door lies along the wall; if either end sits in the cut, the door fills it
        // Door ends in room-local space
        const glm::vec3 hinge = toLocal(door->getGlobalPosition());
        const glm::vec3 end = toLocal(glm::vec3(door->getGlobalTransformMatrix() * glm::vec4(door->getWidth(), 0.0f, 0.0f, 1.0f)));
        for (const glm::vec3& p : {hinge, end}) {
            if (wallDistance(wall, p) > eps) continue;
            const float u = wallU(wall, p);
            if (u >= opening.u0 - eps && u <= opening.u1 + eps) return true;
        }
    }
    return false;
}

bool Room::isInOpening(int wall, const glm::vec3& p) const {
    const float eps = 1e-3f;
    const float u = wallU(wall, p);
    for (const Opening& opening : wallOpenings[wall]) {
        if (u < opening.u0 || u > opening.u1) continue;
        if (opening.y0 > eps || p.y > opening.y1) continue; // Windows
        if (isOpeningBlocked(wall, opening)) continue;
        return true;
    }
    return false;
}
