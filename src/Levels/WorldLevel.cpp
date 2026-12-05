#include "Building/door.h"
#include "Building/room.h"
#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), silhouette(_player) {
    //setup();
}

void WorldLevel::setup() {
    ofLogNotice("WorldLevel") << "Setting up WorldLevel.";
    ofHideCursor();

    player.resetPose(glm::vec3(0, 2, 0));
    player.setIsColliding(std::bind(&WorldLevel::checkRoomCollision, this, std::placeholders::_1));

    ofLogVerbose("WorldLevel") << "Starting player closest door distance: " << player.getClosestDoorDistance();

    rooms.push_back(new Entryway(player,  glm::vec2(-2.5f, -8.5f))); // Should be centered on the origin
    
    Hallway* hall = new Hallway(player, {2.5, -13.501});
    hall->rotate(glm::angleAxis(glm::radians((float)-90.0), glm::vec3(0, 1, 0)));
    rooms.push_back(hall);
    // rooms.push_back(new TestRoom(player, true,  glm::vec2(-15.0f, -15.0f)));

    ofLogNotice("WorldLevel") << "WorldLevel setup complete.";
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
    silhouette.update(deltaTime);

    // ofLogVerbose() << "Fire position: " << player.getFire().getGlobalPosition();

    player.setClosestDoorDistance(std::numeric_limits<float>::max());

    for (Room* r : rooms) {
        r->update(deltaTime);
        for(Door*d : r->getDoors()) {   
            float dist = glm::distance2(player.getPosition(), d->getGlobalPosition() + glm::vec3(0.5, 0, 0) * r->getGlobalOrientation());
            
            if(dist < player.getClosestDoorDistance()) {
                player.setClosestDoorDistance(dist);
                
                if(dist <= player.getActionRange()) {
                    // ofLogVerbose("WorldLevel") << "Player is near a door at position: " << d->getGlobalPosition().x << ", " << d->getGlobalPosition().z;
                    player.setAction([d]() {
                        d->setOpen(!d->isOpen());
                    });
                    player.setDoorState(!d->isOpen());
                }
            }
        }
    }

    // Game ends when player gets caught by the silhouette
    if(silhouette.isActive() && length2(player.getPosition() * glm::vec3(1, 0, 1) - silhouette.getPosition() * glm::vec3(1, 0, 1)) < 0.2f) {
        // Game over
        selectLevel(2);
    }
}

void WorldLevel::draw() {
    player.begin();

    player.draw();

    for (Room* r : rooms) {
        r->draw();
    }

    // Particle Systems
    // Neither system writes depth while blending, so order matters: draw the fire, then write
    // depth for its core, then the smoke. Smoke in front of the flame covers it, smoke behind is hidden.
    player.getFire().draw();
    player.getFire().drawDepth();
    silhouette.draw();

    if (player.getAction()) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(ofColor::white);

        const glm::vec3 camPos = player.getGlobalPosition();
        const glm::vec3 forward = glm::normalize(player.getqForward());
        const glm::vec3 up = glm::normalize(player.getqUp());
        const glm::vec3 right = glm::normalize(player.getqSide());

        // 2.5 units in front of camera, slightly down from eye level
        const glm::vec3 promptPos = camPos + forward * 2.5f - up * 0.35f - right * 0.25f;

        ofDrawBitmapString((player.getDoorState() ? "Press E to open door" : "Press E to close door"),
                        promptPos.x, promptPos.y, promptPos.z);

        ofPopStyle();
        ofEnableDepthTest();
    }

    player.end();
}

void WorldLevel::exit() {
    ofLogVerbose("WorldLevel") << "Exiting WorldLevel and cleaning up resources.";

    for( auto room : rooms) {
        delete room;
    }

    rooms.clear();
}

bool WorldLevel::checkRoomCollision(const glm::vec3& other) {
    for (const Room* r : rooms) {
        // Cheap rejection: skip rooms whose bounding circle (+ wall padding and a door swing) is out of reach
        const float reach = 0.5f * std::sqrt(r->getWidth() * r->getWidth() + r->getLength() * r->getLength()) + DEFAULT_DOOR_WIDTH;
        const glm::vec3 center = r->getCenter();
        if (distance2(glm::vec2(other.x, other.z), glm::vec2(center.x, center.z)) < reach * reach && r->isColliding(other)) {
            ofLogVerbose("WorldLevel") << "Collision detected with room at position: " << r->getPosition().x << ", " << r->getPosition().z;
            ofLogVerbose("WorldLevel") << "Player position: " << other.x << ", " << other.z;
            return true;
        }
    }
    return false;
}