#include "Building/room.h"

LightningRoom::LightningRoom(const Player& player, float width, float length, const glm::vec2& position) : EventRoom(player, true, width, length, position) {}
LightningRoom::LightningRoom(const Player&, const glm::vec2& position) : LightningRoom(player, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, position) {}

void LightningRoom::setup() {
    LOG_NOTICE << "Setting up room";

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/Lightning/chrysanthemum-and-artichoke-wallcovering-882-mm-architextures.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Lightning/wood_44_256_.png");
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

    if(!stretchSse.load("shaders/Rooms/Lightning/stretch")) {
        LOG_ERROR << "Failed to load light shader";
    } else {
        LOG_NOTICE << "Light Shader loaded";
    }

    if(!lightningSse.load("shaders/Rooms/Lightning/lightning")) {
        LOG_ERROR << "Failed to load light shader";
    } else {
        LOG_NOTICE << "Light Shader loaded";
    }

    glm::quat zTurn = glm::angleAxis(glm::radians(90.0f), glm::vec3(0, 0, 1));
    glm::quat yTurn = glm::angleAxis(glm::radians(90.0f),  glm::vec3(0, 1, 0));
    glm::quat xTurn = glm::angleAxis(glm::radians(90.0f),  glm::vec3(1, 0, 0));
    
    if(!radioCabinet.load("models/British/radio on cabinet.glb")) {
        LOG_ERROR << "Loading radio model failed";
    } else {
        LOG_NOTICE << "Radio model loaded";
        radioCabinet.setScaleNormalization(false);
        radioCabinet.disableMaterials();
    }
    radioCabinet.setParent(*this);
    radioCabinet.setPosition({1, 0, 5});
    radioCabinet.setRotation(0, 180, 0, 0, 1);
    radioCabinet.setOrientation(xTurn * yTurn * yTurn * zTurn);
    addObject(&radioCabinet);


    if(!tableSet.load("models/British/Full table set.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Table set model loaded";
        tableSet.setScaleNormalization(false);
        tableSet.disableMaterials();
    }
    tableSet.setParent(*this);
    tableSet.setPosition(getCenter() + glm::vec3(0, 0.01, 0));
    tableSet.setRotation(0, 180, 0, 0, 1);
    tableSet.setScale(0.018); // Dude's tableware is for titans 😭
    addObject(&tableSet);

    // TODO: Add more models

    if(!thunder.load("Sound/Lightning/soundmarker33-thunder-clap-512544.mp3")) LOG_ERROR << "Thunder sound failed to load";
    else LOG_NOTICE << "Thunder sound loaded";
}