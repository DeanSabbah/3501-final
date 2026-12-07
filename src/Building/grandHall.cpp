#include "Building/room.h"

GrandHall::GrandHall(const Player& player, float width, float length, glm::vec2 position) : EventRoom(player, false, width, length, position) {
    setup();
}

GrandHall::GrandHall(const Player& player, glm::vec2 position) : GrandHall(player, 25.0f, 30.0f, position){}

void GrandHall::setup() {
    ofLogNotice("GrandHall") << "Setting up GrandHall";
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
    
    if(mainDoor) delete mainDoor;
    doors.clear();

    mainDoor = new DoubleDoor();
    mainDoor->setParent(*this);
    mainDoor->setPosition(width/2 - mainDoor->getWidth()/2, 0.0f, 0.0f); // Centered on front wall, in the cut generateQuads makes
    mainDoor->lock();
    doors.push_back(mainDoor);

    if(lightSwitch.load("data/Sound/GrandHall/soundreality-switch-trimmed.mp3")) {
        ofLogNotice("GrandHall") << "Light switch sound loaded";
    } else ofLogError("GrandHall") << "Loading light switch sound failed";
    if(whoosh.load("data/Sound/GrandHall/dragon-studio-simple-whoosh-trimmed.mp3")) {
        ofLogNotice("GrandHall") << "Whoosh sound loaded";
        whoosh.setVolume(0.6);
    } else ofLogError("GrandHall") << "Loading whoosh sound failed";
    if(hum.load("data/Sound/GrandHall/freesound_community-light_hum102-88709.mp3")) {
        ofLogNotice("GrandHall") << "Light hum sound loaded";
        hum.setVolume(0.02);
        hum.setLoop(true);
    } else ofLogError("GrandHall") << "Loading light hum sound failed";

    generateQuads();

    eventLen = 3.0f;

    if(!lightShader.load("shaders/Rooms/Hallway/light")) {
        ofLogError("GrandHall") << "Failed to load light shader";
    } else ofLogNotice("GrandHall") << "Light Shader loaded";

    if(!sse.load("shaders/Rooms/GrandHall/sse")) {
        ofLogError("GrandHall") << "Failed to load sse shader";
    } else ofLogNotice("GrandHall") << "Sse Shader loaded";
}

void GrandHall::update(float deltaTime) {
    Room::update(deltaTime);

    silhouette->update(deltaTime);

    bool conditions = isInside(player) && glm::distance2(mainDoor->getGlobalPosition(), player.getGlobalPosition()) > 25.0f;
    if(conditions && (!eventTriggered || inProgress))
        event();
}

void GrandHall::setLightUniforms() const {
    Room::setLightUniforms();

    if(eventTriggered)
        lightShader.setUniform3f("lightPos", glm::vec3(getGlobalTransformMatrix() * glm::vec4(width/2, height, length/2, 1.0f)));
    else
        lightShader.setUniform3f("lightPos", player.getGlobalPosition());
    lightShader.setUniform1f("lightStrength", getComplete() * 10);
    lightShader.setUniform1i("useTexture", 1); 
}

void GrandHall::draw() const {
    Room::draw(); 

    if(eventTriggered) {
        lightShader.begin();
        player.draw(&lightShader);
        lightShader.end();
    }

    silhouette->draw();
}

void GrandHall::event() {
    if(!eventTriggered) {
        eventTriggered = true;
        inProgress = true;
        eventTime = GameClock::time;

        mainDoor->setOpen(false);
        mainDoor->lock();

        if(!lightShader.load("shaders/Rooms/GrandHall/light")) {
            ofLogError("GrandHall") << "Loading new light shader failed";
        } else ofLogNotice("GrandHall") << "New light shader loaded";
        whoosh.play();
    }

    if(GameClock::time - eventTime > eventLen) {
        inProgress = false;
        silhouette->toggleActive();
        lightSwitch.play();
        hum.play();
    }
}