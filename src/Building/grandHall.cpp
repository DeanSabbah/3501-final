#include "Building/room.h"

GrandHall::GrandHall(const Player& player, float width, float length, const glm::vec2& position) : EventRoom(player, false, width, length, position) {}

GrandHall::GrandHall(const Player& player, const glm::vec2& position) : GrandHall(player, 25.0f, 30.0f, position){}

void GrandHall::setup() {
    LOG_NOTICE << "Setting up GrandHall";
    height = 10.0f; // Taller than the other rooms. Set before generateQuads so the walls use it
    silhouette = new Silhouette(player);
    silhouette->setParent(*this);
    silhouette->setPosition(width/2, 0, length/2); // Centre of the floor
    silhouette->setup();

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/GrandHall/blocks1.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/GrandHall/hp_floor_tiles_03.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/GrandHall/ceiling.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    
    if(mainDoor) {
        removeObject(mainDoor);
        delete mainDoor;
    }
    doors.clear();

    mainDoor = new DoubleDoor();
    mainDoor->setParent(*this);
    mainDoor->setPosition(width/2 - mainDoor->getWidth()/2, 0.0f, 0.0f); // Centered on front wall, in the cut generateQuads makes
    mainDoor->lock();
    doors.push_back(mainDoor);
    addObject(mainDoor);

    if(lightSwitch.load("data/Sound/GrandHall/soundreality-switch-trimmed.mp3")) {
        LOG_NOTICE << "Light switch sound loaded";
    } else LOG_ERROR << "Loading light switch sound failed";
    if(whoosh.load("data/Sound/GrandHall/dragon-studio-simple-whoosh-trimmed.mp3")) {
        LOG_NOTICE << "Whoosh sound loaded";
        whoosh.setVolume(0.6);
    } else LOG_ERROR << "Loading whoosh sound failed";
    if(hum.load("data/Sound/GrandHall/freesound_community-light_hum102-88709.mp3")) {
        LOG_NOTICE << "Light hum sound loaded";
        hum.setVolume(0.02);
        hum.setLoop(true);
    } else LOG_ERROR << "Loading light hum sound failed";

    generateQuads();

    eventLen = 3.0f;

    if(!lightShader.load("shaders/Rooms/Hallway/light")) {
        LOG_ERROR << "Failed to load light shader";
    } else LOG_NOTICE << "Light Shader loaded";

    if(!sse.load("shaders/Rooms/GrandHall/sse")) {
        LOG_ERROR << "Failed to load sse shader";
    } else LOG_NOTICE << "Sse Shader loaded";
}

void GrandHall::update(float deltaTime) {
    Room::update(deltaTime);

    silhouette->update(deltaTime); // Particle systems aren't room objects

    bool conditions = isInside(player) && glm::distance2(mainDoor->getGlobalPosition(), player.getGlobalPosition()) > 25.0f;
    if(conditions && (!eventTriggered || inProgress))
        event();
}

void GrandHall::setLightUniforms() const {
    Room::setLightUniforms();

    if(eventTriggered)
        lightShader.setUniform3f("lightPos", getGlobalCenter() + glm::vec3(0, height, 0));
    else
        lightShader.setUniform3f("lightPos", player.getGlobalPosition());
    lightShader.setUniform1f("lightStrength", (eventState == 2) * 10);
    lightShader.setUniform1i("useTexture", 1); 
}

void GrandHall::setSseUniforms() {
    sse.setUniformMatrix4f("cameraViewProjection", player.getModelViewProjectionMatrix());
    sse.setUniform3f("silhouettePos", silhouette->getGlobalPosition());
    sse.setUniform3f("cameraPos", player.getGlobalPosition());
    sse.setUniform1f("maxDistance", 15.0f);
    sse.setUniform1f("aspect", ofGetWidth() / (float)ofGetHeight());
    sse.setUniform1f("time", ofGetElapsedTimef());
    sse.setUniform1f("maxZoom", 0.35f);
    sse.setUniform1f("maxStretch", 0.6f);
    sse.setUniform1f("maxBlur", 0.1f);
}

void GrandHall::draw() const {
    lightShader.begin();
    setLightUniforms();

    Room::draw();

    lightShader.end();

    silhouette->draw(); // Particle systems aren't room objects
}

void GrandHall::event() {
    switch(eventState) {
        case 0:
            eventTriggered = true;
            inProgress = true;
            eventTime = GameClock::time;

            notifyJover();
            updateDebuff(15 - glm::distance(player.getPosition(), silhouette->getGlobalPosition()));

            mainDoor->setOpen(false);
            mainDoor->lock();

            if(!lightShader.load("shaders/Rooms/GrandHall/light")) {
                LOG_ERROR << "Loading new light shader failed";
            } else LOG_NOTICE << "New light shader loaded";
            
            setPlayerShader(lightShader);
            extinguishFire(getGlobalCenter() + glm::vec3(0, height, 0));

            SoundManager::stopAll();
            whoosh.play();

            eventState++;
            break;
        case 1:
            if(!(GameClock::time - eventTime > eventLen)) return; // Add suspense

            setSseShader(&sse, [this]() -> void { setSseUniforms(); });

            eventTime = std::numeric_limits<float>::max();

            silhouette->toggleActive();
            lightSwitch.play();
            hum.play();

            eventState++;
            break;
        case 2:
            if((distance2(player.getPosition() * glm::vec3(1, 0, 1), silhouette->getGlobalPosition() * glm::vec3(1, 0, 1)) > 1.5f)) return;
            
            signalGameOver();
            inProgress = false;

            resetPlayerShader();
            lightFire();

            setSseShader(nullptr, [this]() -> void {}); // Reset sse shader

            eventState++;
            break;
    }
}