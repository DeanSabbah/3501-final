#include "Building/room.h"

CryingRoom::CryingRoom(const Player& player, float width, float length, const glm::vec2& position) : Room(player, true, width, length, position) {}
CryingRoom::CryingRoom(const Player& player, const glm::vec2& position) : CryingRoom(player, DEFAULT_ROOM_WIDTH - 2.5, DEFAULT_ROOM_LENGTH, position) {}

void CryingRoom::setup() {
    LOG_NOTICE << "Setting up room";

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/Crying/crazing-tile-triangle-610-mm-architextures.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Crying/floor_tile.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/Hallway/Horror_Stone_13-512x512.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);

    generateQuads();

    if(!lightShader.load("shaders/Rooms/Hallway/light")) {
        LOG_ERROR << "Failed to load light shader";
    } else {
        LOG_NOTICE << "Light Shader loaded";
    }

    if(!guy.load("models/Crying/cry.glb")) LOG_ERROR << "Character model failed to load";
    else {
        LOG_NOTICE << "Character model loaded";
        guy.setScaleNormalization(false);
        guy.disableMaterials();
        guy.setRotation(0, 180, 0, 0, 1);
        if(!guy.setLookBone("head", {0, 0, -1})) LOG_ERROR << "Head bone not found";
    }
    guy.setParent(*this);
    guy.setPosition({1, 0, 9}); // Should put it in the back right corner
    guy.setScale(1.4);
    guy.setOrientation(glm::angleAxis(glm::radians(135.0f), glm::vec3(0, 1, 0)));
    guy.getAnimation(3).setLoopState(OF_LOOP_NORMAL); // Crying animation (I think 😅)
    guy.getAnimation(3).play();
    roomObjects.push_back(&guy);

    if(!deadTub.load("models/Crying/bodyBath.glb")) LOG_ERROR << "Tub model failed to load";
    else {
        LOG_NOTICE << "Tub model loaded";
        deadTub.setScaleNormalization(false);
        deadTub.disableMaterials();
        deadTub.setRotation(0, 180, 0, 0, 1);
    }
    deadTub.setParent(*this);
    deadTub.setPosition(1, 0.1, 5);
    deadTub.setScale(0.5);
    deadTub.setOrientation(glm::angleAxis(glm::radians(90.0f), glm::vec3(0, 1, 0)));
    roomObjects.push_back(&deadTub);

    if(!sink.load("models/Crying/sink.glb")) LOG_ERROR << "Sink model failed to load";
    else {
        LOG_NOTICE << "sink model loaded";
        sink.setScaleNormalization(false);
        sink.disableMaterials();
        sink.setRotation(0, 180, 0, 0, 1);
    }
    sink.setParent(*this);
    sink.setPosition(length - 2.5, 1.20, 7.5);
    sink.setOrientation(glm::angleAxis(glm::radians(180.0f), glm::vec3(0, 1, 0)));
    roomObjects.push_back(&sink);

    if(!toilet.load("models/Crying/toilet.glb")) LOG_ERROR << "Toilet model failed to load";
    else {
        LOG_NOTICE << "toilet model loaded";
        toilet.setScaleNormalization(false);
        toilet.disableMaterials();
        toilet.setRotation(0, -90, 1, 0, 0);
    }
    toilet.setParent(*this);
    toilet.setPosition(length - 3.0, 0.3, 2.5);
    toilet.setOrientation(glm::angleAxis(glm::radians(-90.0f), glm::vec3(0, 1, 0)));
    roomObjects.push_back(&toilet);
    
    initialDistance = glm::distance(player.getPosition(), guy.getGlobalPosition());

    if(!crying.load("Sound/Crying/crying_joined.mp3")) {
        LOG_ERROR << "Loading crying sound failed";
    } else {
        LOG_NOTICE << "Crying sound loaded";
        crying.setLoop(true);
        crying.play();
    }

    rain.setup();
    rain.setPosition(getGlobalCenter() + glm::vec3(0, 4.5, 10.01)); // Put it right outside the room, not parenting because the orientation needs to stay the same for all of them
}

void CryingRoom::update(float deltaTime) {
    if(isInside(player)) {
        guy.setLookTarget(player.getPosition());
        if(guy.getAnimation(3).isPlaying()) {
            guy.stopAllAnimations();
            guy.getAnimation(4).play();
        }
        if(crying.isPlaying()) crying.stop();
    }
    else {
        if(!guy.getAnimation(3).isPlaying()) {
            guy.clearLookTarget();
            guy.stopAllAnimations();
            guy.getAnimation(3).play();
        }
        if(!crying.isPlaying()) crying.play();
    }

    Room::update(deltaTime);
    // Crying gets louder as the player gets closer to the dude (+5 to account for room size)
    crying.setVolume((muffled() ? 0.1 : 1.0) * ofClamp((initialDistance + 5) * 2 / glm::distance2(player.getPosition(), guy.getGlobalPosition()), 0.001, 1));
}

void CryingRoom::draw() const {
    lightShader.begin();
    setLightUniforms();

    Room::draw();

    lightShader.end();

    rain.draw();
}