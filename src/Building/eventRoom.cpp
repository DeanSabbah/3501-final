#include "Building/room.h"

EventRoom::EventRoom(const Player& _player, bool window, float _width, float _length, glm::vec2 _position) : Room(_player, window, _width, _length, _position) {}

// Test Room
TestRoom::TestRoom(const Player& _player, bool window, float _width, float _length, glm::vec2 _position) : EventRoom(_player, window, _width, _length, _position) {
    setup();
}
TestRoom::TestRoom(const Player& _player, float _width, float _length, glm::vec2 _position) : TestRoom(_player, false, _width, _length, _position) {}
TestRoom::TestRoom(const Player& _player, bool window, glm::vec2 _position) : TestRoom(_player, window, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, _position) {}
TestRoom::TestRoom(const Player& _player, glm::vec2 _position) : TestRoom(_player, false, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, _position) {}

void TestRoom::setup() {
    ofLogNotice("TestRoom") << "Setting up TestRoom at position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;
    eventLen = 5.0f;

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/tex.png");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/tex.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/tex.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);

    mainDoor->unlock();

    generateQuads();
    
    if(!testModel.load("models/British/Full table set.glb")) {
        ofLogError("BritishRoom") << "Loading table set model failed";
    } else {
        ofLogNotice("BritishRoom") << "Table set model loaded";
        testModel.setScaleNormalization(false);
        testModel.disableMaterials();
    }

    testModel.setParent(*this);
    testModel.setPosition(getLocalCenter() + glm::vec3(0, 0.01, 0));
    testModel.setOrientation(glm::angleAxis(glm::radians(180.0f), glm::vec3(0, 0, 1)));
    testModel.setScale(0.018); // Dude's tableware is for titans 😭
    addObject(&testModel);

    if(!lightShader.load("shaders/Rooms/Hallway/light")) { // I'll treat this as the default shader
        ofLogError("TestRoom") << "Failed to load light shader";
    } else {
        ofLogNotice("TestRoom") << "Light Shader loaded";
    }

    ofLogVerbose("TestRoom") << "TestRoom done setting up";
}

void TestRoom::update(float deltaTime) {
    if(!eventTriggered && !inProgress && isInside(player)) {
        event();
    } else if(eventTriggered && inProgress) {
        if(GameClock::time - eventTime >= eventLen) {
            inProgress = false;
            ofLogNotice("TestRoom") << "Event finished!";
        }
    }
    Room::update(deltaTime);
}

void TestRoom::draw() const {
    lightShader.begin();
    setLightUniforms();
    Room::draw();

    lightShader.end();
}

void TestRoom::event() {
    eventTriggered = true;
    inProgress = true;

    eventTime = GameClock::time;

    mainDoor->setOpen(true);

    ofLogNotice("TestRoom") << "Event triggered!";
    ofLogVerbose("TestRoom") << "Event started at time: " << eventTime;
    ofLogVerbose("TestRoom") << "Player position: " << player.getPosition().x << ", " << player.getPosition().y << ", " << player.getPosition().z;
    ofLogVerbose("TestRoom") << "Room position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;
}