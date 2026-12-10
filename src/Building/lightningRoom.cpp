#include "Building/room.h"

LightningRoom::LightningRoom(const Player& player, float width, float length, glm::vec2 position) : EventRoom(player, true, width, length, position) {
    setup();
}
LightningRoom::LightningRoom(const Player&, glm::vec2 position) : LightningRoom(player, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, position) {}

void LightningRoom::setup() {
    ofLogNotice("LightningRoom") << "Setting up room";

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/Lightning/chrysanthemum-and-artichoke-wallcovering-882-mm-architextures.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Lightning/wood_44_256_.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/Hallway/Horror_Stone_13-512x512.png");
}