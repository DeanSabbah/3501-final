#include "Levels/Level.h"

GameLevel::GameLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), terrain(player) {
    //setup();
}

void GameLevel::setup() {
    LOG_NOTICE << "Setting up GameLevel.";
    ofHideCursor();

    gameOver = false;

    player.setIsColliding(std::bind(&GameLevel::checkRoomCollision, this, std::placeholders::_1));
    player.reset();

    interestRooms = 0;

    Room::bindTestAction([this](ActionItem* a, const glm::vec3 pos) -> void { player.setAction(a, pos); });
    Room::bindSetShader([this](const ofShader& shader) -> void { player.setShader(shader); });
    Room::bindResetShader([this]() -> void { player.resetShader(); });
    Room::bindExtiguishFire([this](const glm::vec3& pos) -> void { player.extinguishFire(pos); });
    Room::bindLightFire([this]() -> void { player.lightFlame(); });
    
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
    finalRoom->bindJover([this]() -> void { player.itsJover(); });
    finalRoom->bindUpdateDebuff([this](float debuff) -> void { player.setDebuff(debuff); });
    finalRoom->bindSignalGameover([this]() -> void { gameOverSlot(); });
    rooms.push_back(finalRoom);

    for (auto r : rooms) {
        r->setup(); // Do setup after room placement
    }

    // TestRoom* test = new TestRoom(player, true,  glm::vec2(-15.0f, -30.0f));
    // test->rotate(glm::angleAxis(glm::radians(180.0f), glm::vec3(0, 1, 0)));    
    // rooms.push_back(test);

    // skybox setup;
    skybox.load("textures/Skybox/PSX_NIGHTSKY.hdr", 512);

    terrain.setup();
    terrain.setPosition({-22.5, -0.001, -7.5}); // Slightly bellow the floors

    // Sound setup
    if(!rain.load("Sound/dragon-studio-heavenly-rain-sounds-loop-eq.mp3")) LOG_ERROR << "Rain sound failed to load";
    else LOG_NOTICE << "Rain sound loaded";
    rain.setLoop(true);
    rain.setVolume(0.7);
    rain.play();

    // Fbo setup
    ofFbo::Settings settings;
    settings.width = ofGetWidth();
    settings.height = ofGetHeight();
    settings.internalformat = GL_RGBA;
    settings.textureTarget = GL_TEXTURE_2D;
    settings.useDepth = true;
    sseFbo.allocate(settings);
    pixelFbo.allocate(settings);

    if(!pixelShader.load("shaders/pixel")) LOG_ERROR << "Pixel shader failed to load";
    else LOG_NOTICE << "Pixel shader loaded";

    makeQuad();

    LOG_NOTICE << "GameLevel setup complete.";
}

void GameLevel::update(float deltaTime) {
    if(gameOver) selectLevel(2);
    
    player.setClosestAction(std::numeric_limits<float>::max());
    player.update(deltaTime);

    int roomsVisited = 0;

    for (Room* r : rooms) {
        r->update(deltaTime);
        roomsVisited += r->getVisited();
    }
    
    // Only unlock before the final event; once it triggers it locks the door itself and it must stay locked
    if(roomsVisited >= interestRooms && !finalRoom->getTriggered() && finalRoom->getMainDoor()->isLocked()) finalRoom->getMainDoor()->unlock();
}

void GameLevel::draw() {
    sseFbo.begin();
    ofClear(0, 0, 0, 255);
    ofEnableDepthTest();

    player.begin();
    
    terrain.draw();

    skybox.drawIrradiance();
    skybox.drawCubeMap();

    for (Room* r : rooms) {
        r->draw();
    }

    // Player
    player.draw();

    player.end();
    sseFbo.end();

    ofDisableDepthTest();

    // Pass 1: room sse into pixelFbo (plain copy when no sse is active)
    pixelFbo.begin();
    ofClear(0, 0, 0, 255);

    // TODO: Make dynamic. Needs to be able to handle different sse
    if(finalRoom->getTriggered()) {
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

    sseFbo.getTexture().bind();
    quad.draw();
    sseFbo.getTexture().unbind();

    if(finalRoom->getTriggered()) {
        finalRoom->getSse().end();
    }
    pixelFbo.end();

    // Pass 2: pixelate the result to the screen
    pixelShader.begin();
    pixelFbo.getTexture().bind();
    quad.draw();
    pixelFbo.getTexture().unbind();
    pixelShader.end();

    ofEnableDepthTest();

    if (player.action) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(fontColor);

        // ofDrawBitmapString((player.getDoorState() ? "Press E to open door" : "Press E to close door"),
                        // ofGetWidth()/2.0f - 50.0f * ofGetWidth()/1280.0f, ofGetHeight()/2.0f + ofGetHeight() * 0.2f);

        string actionMessage = "Press E to " + player.action->getActionString();

        font.drawString(actionMessage, ofGetWidth()/2.0f - (font.stringWidth(actionMessage)/2.0f), ofGetHeight()/2.0f + ofGetHeight() * 0.2f);

        ofPopStyle();
        ofEnableDepthTest();
    }
}

void GameLevel::exit() {
    LOG_VERBOSE << "Exiting GameLevel and cleaning up resources.";

    for( auto room : rooms) {
        delete room;
    }

    finalRoom = nullptr;

    rooms.clear();
}

bool GameLevel::checkRoomCollision(const glm::vec3& other) {
    for (const Room* r : rooms) {
        const float reach = 0.5f * std::sqrt(r->getWidth() * r->getWidth() + r->getLength() * r->getLength()) + DEFAULT_DOOR_WIDTH;
        const glm::vec3 center = r->getGlobalCenter();
        if (distance2(glm::vec2(other.x, other.z), glm::vec2(center.x, center.z)) < reach * reach && r->isColliding(other)) {
            LOG_VERBOSE << "Collision detected with room at position: " << r->getPosition().x << ", " << r->getPosition().z;
            LOG_VERBOSE << "Player position: " << other.x << ", " << other.z;
            return true;
        }
    }
    return false;
}

void GameLevel::makeQuad() {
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