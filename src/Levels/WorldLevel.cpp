#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel) {
    //setup();
}

void WorldLevel::setup() {
    ofLogNotice("WorldLevel") << "Setting up WorldLevel.";
    ofHideCursor();

    player.setIsColliding(std::bind(&WorldLevel::checkRoomCollision, this, std::placeholders::_1));
    player.reset();

    ofLogVerbose("WorldLevel") << "Starting player closest door distance: " << player.getClosestDoorDistance();

    rooms.push_back(new Entryway(player,  glm::vec2(-2.5f, -7.5f)));
    
    Hallway* hall = new Hallway(player, {2.5, -12.501});
    hall->rotate(glm::angleAxis(glm::radians((float)-90.0), glm::vec3(0, 1, 0)));
    rooms.push_back(hall);
    
    finalRoom = new GrandHall(player, glm::vec2(-17.501f, -22.5f));
    finalRoom->rotate(glm::angleAxis(glm::radians((float)-90.0), glm::vec3(0, 1, 0)));
    rooms.push_back(finalRoom);
    
    // rooms.push_back(new TestRoom(player, true,  glm::vec2(-15.0f, -15.0f)));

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
    if(finalRoom->getTriggered()) {
        player.itsJover(); // Have to do it here because SOMEONE made the room's player reference const. And SOMEONE doesn't want to change it...
        player.setDebuff(15 - glm::distance(player.getPosition(), silhouette->getGlobalPosition()));
    }
     
    player.update(deltaTime);

    player.setClosestDoorDistance(std::numeric_limits<float>::max());

    for (Room* r : rooms) {
        r->update(deltaTime);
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
}

void WorldLevel::draw() {
    sseFbo.begin();
    ofClear(0, 0, 0, 255);
    ofEnableDepthTest();

    player.begin();

    // if(!finalRoom->getTriggered())

    for (Room* r : rooms) {
        r->draw();
    }

    // Player
    if(!finalRoom->getTriggered()) {
        player.draw();
        player.getFire().draw();
    }
    
    if (player.getAction()) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(ofColor::white);

        const glm::vec3 camPos = player.getGlobalPosition();
        const glm::vec3 forward = glm::normalize(player.getqForward());
        const glm::vec3 up = glm::normalize(player.getqUp());
        const glm::vec3 right = glm::normalize(player.getqSide());

        const glm::vec3 promptPos = camPos + forward * 2.5f - up * 0.35f - right * 0.25f;

        ofDrawBitmapString((player.getDoorState() ? "Press E to open door" : "Press E to close door"),
                        promptPos.x, promptPos.y, promptPos.z);

        ofPopStyle();
        ofEnableDepthTest();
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