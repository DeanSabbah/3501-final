#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), skybox(player) {
    //setup();
}

void WorldLevel::setup() {
    ofLogNotice("WorldLevel") << "Setting up WorldLevel.";
    ofHideCursor();

    player.setIsColliding(std::bind(&WorldLevel::checkRoomCollision, this, std::placeholders::_1));
    player.reset();

    ofLogVerbose("WorldLevel") << "Starting player closest door distance: " << player.getClosestDoorDistance();

    interestRooms = 0;

    rooms.push_back(new Entryway(player,  glm::vec2(-2.5f, -7.5f)));
    
    Hallway* hall = new Hallway(player, {2.5, -12.5001});
    hall->rotate(glm::angleAxis(glm::radians(-90.0f), glm::vec3(0, 1, 0)));
    rooms.push_back(hall);

    OldMan* oldRoom = new OldMan(player, {-17.5, -7.5});
    rooms.push_back(oldRoom);
    interestRooms++;
    
    BritishRoom* brit = new BritishRoom(player, {2.5, -12.5002});
    brit->rotate(glm::angleAxis(glm::radians(180.0f), glm::vec3(0, 1, 0)));
    brit->bindPlayerFreeze(std::bind(&Player::setFreeze, &player, std::placeholders::_1));
    brit->bindPlayerMove(std::bind(&Player::movePlayer, &player, std::placeholders::_1));
    rooms.push_back(brit);
    interestRooms++;

    finalRoom = new GrandHall(player, glm::vec2(-17.5001f, -22.5f));
    finalRoom->rotate(glm::angleAxis(glm::radians((float)-90.0), glm::vec3(0, 1, 0)));
    rooms.push_back(finalRoom);

    // rooms.push_back(new TestRoom(player, true,  glm::vec2(-15.0f, -15.0f)));

    skybox.setup();

    // Fbo setup
    ofFbo::Settings settings;
    settings.width = ofGetWidth();
    settings.height = ofGetHeight();
    settings.internalformat = GL_RGBA;
    settings.textureTarget = GL_TEXTURE_2D;
    settings.useDepth = true;
    sseFbo.allocate(settings);

    makeQuad();

    silhouette = finalRoom->getSihlouette();

    ofLogNotice("WorldLevel") << "WorldLevel setup complete.";
}

void WorldLevel::update(float deltaTime) {
    if(finalRoom->getComplete()) {
        player.itsJover(); // Have to do it here because SOMEONE made the room's player reference const. And SOMEONE doesn't want to change it...
        player.setDebuff(15 - glm::distance(player.getPosition(), silhouette->getGlobalPosition()));
    }
     
    player.update(deltaTime);

    player.setClosestDoorDistance(std::numeric_limits<float>::max());

    int roomsVisited = 0;

    for (Room* r : rooms) {
        r->update(deltaTime);
        roomsVisited += r->getVisited();
        for(Door*d : r->getDoors()) {   
            float dist = glm::distance2(player.getPosition(), d->getGlobalPosition() + r->getGlobalOrientation() * glm::vec3(d->getWidth() / 2, 0, 0));
            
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
    if(silhouette->isActive() && length2(player.getPosition() * glm::vec3(1, 0, 1) - silhouette->getGlobalPosition() * glm::vec3(1, 0, 1)) < 0.2f) {
        // Game over
        selectLevel(2);
    }
    // Only unlock before the final event; once it triggers it locks the door itself and it must stay locked
    if(roomsVisited >= interestRooms && !finalRoom->getTriggered() && finalRoom->getMainDoor()->isLocked()) finalRoom->getMainDoor()->unlock();
}

void WorldLevel::draw() {
    sseFbo.begin();
    ofClear(0, 0, 0, 255);
    ofEnableDepthTest();

    player.begin();

    skybox.draw();

    for (Room* r : rooms) {
        r->draw();
    }

    // Player
    if(!finalRoom->getTriggered()) {
        player.draw();
        player.getFire().draw();
    }
    
    player.end();
    sseFbo.end();

    if(finalRoom->getComplete()) {
        ofShader& sse = finalRoom->getSse();
        sse.begin();
        sse.setUniformMatrix4f("cameraViewProjection", player.getModelViewProjectionMatrix());
        sse.setUniform3f("silhouettePos", finalRoom->getSihlouette()->getGlobalPosition());
        sse.setUniform3f("cameraPos", player.getGlobalPosition());
        sse.setUniform1f("maxDistance", 15.0f);
        sse.setUniform1f("aspect", ofGetWidth() / (float)ofGetHeight());
        sse.setUniform1f("time", ofGetElapsedTimef());
        sse.setUniform1f("maxZoom", 0.35f);
        sse.setUniform1f("maxStretch", 0.6f);
        sse.setUniform1f("maxBlur", 0.1f);
    }

    ofDisableDepthTest();
    sseFbo.getTexture().bind();
    quad.draw();
    sseFbo.getTexture().unbind();
    ofEnableDepthTest();

    if(finalRoom->getComplete()) {
        finalRoom->getSse().end();
    }
    
    if (player.getAction()) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(fontColor);

        // ofDrawBitmapString((player.getDoorState() ? "Press E to open door" : "Press E to close door"),
                        // ofGetWidth()/2.0f - 50.0f * ofGetWidth()/1280.0f, ofGetHeight()/2.0f + ofGetHeight() * 0.2f);

        string actionMessage = player.getDoorState() ? "Press E to open door" : "Press E to close door";

        font.drawString(actionMessage, ofGetWidth()/2.0f - (font.stringWidth(actionMessage)/2.0f), ofGetHeight()/2.0f + ofGetHeight() * 0.2f);

        ofPopStyle();
        ofEnableDepthTest();
    }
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

void WorldLevel::makeQuad() {
    quad.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);

    // Top Left
    quad.addVertex(glm::vec3(0, 0, 0));
    quad.addTexCoord(glm::vec2(0, 0));

    // Top Right
    quad.addVertex(glm::vec3(ofGetWidth(), 0, 0));
    quad.addTexCoord(glm::vec2(1, 0));

    // Bottom Left
    quad.addVertex(glm::vec3(0, ofGetHeight(), 0));
    quad.addTexCoord(glm::vec2(0, 1));

    // Bottom Right
    quad.addVertex(glm::vec3(ofGetWidth(), ofGetHeight(), 0));
    quad.addTexCoord(glm::vec2(1, 1));
}