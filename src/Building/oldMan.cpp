#include "Building/room.h"

// Animations are a little jank... oh well

OldMan::OldMan(const Player& player, float width, float length, const glm::vec2& position) : EventRoom(player, true, width, length, position) {}
// Will be on the same side as entry way, so need to take into account it's size
OldMan::OldMan(const Player& player, const glm::vec2& position) : OldMan(player, DEFAULT_ROOM_WIDTH - 2.5, DEFAULT_ROOM_LENGTH, position){}

void OldMan::setup() {
    LOG_NOTICE << "Setting up room";

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/OldMan/rebel-walls-marmaris-peacock-500-mm-architextures.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/Hallway/Horror_Floor_13-512x512.png");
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

    if(!guy.load("models/OldMan/Sleeping Idle.fbx")) {
        LOG_ERROR << "Loading guy model failed";
    } else {
        LOG_NOTICE << "Guy model loaded";
        guy.setScaleNormalization(false);
        guy.addAnimationsFrom("models/OldMan/Getting Up.fbx");
        guy.addAnimationsFrom("models/OldMan/Old Man Idle.fbx");
        guy.disableMaterials();
    }
    // Model positions are room-local: they're drawn under the room's transform, so they follow its rotation
    guy.setParent(*this);
    guy.setPosition(3.85, 0.25, 4.9); // On top of mattress
    guy.setRotation(0, 180, 0, 0, 1);
    guy.setScale(0.000014); // Dude is a titan 😭
    guy.playOnly(0, OF_LOOP_NORMAL); // eepy
    addObject(&guy);

    initialDistance = glm::distance(player.getPosition(), guy.getGlobalPosition());

    if(!bed.load("models/OldMan/psx_bed.glb")) {
        LOG_ERROR << "Loading bed model failed";
    } else {
        LOG_NOTICE << "Bed model loaded";
        bed.setScaleNormalization(false);
        bed.disableMaterials();
    }

    bed.setParent(*this);
    bed.setPosition(width/2, 0.25, length/2); // Hide legs
    bed.setRotation(0, 180, 0, 0, 1);
    bed.setScale(0.75);
    addObject(&bed);

    if(!snoring.load("Sound/OldMan/nusretalbayrak-snoring-trimmed.mp3")) {
        LOG_ERROR << "Loading snoring sound failed";
    } else {
        LOG_NOTICE << "Snoring sound loaded";
        snoring.setLoop(true);
        snoring.play();
    }

    if(!pleading.load("Sound/OldMan/pleading.mp3")) {
        LOG_ERROR << "Loading pleading sound failed";
    } else {
        LOG_NOTICE << "Pleading sound loaded";
    }

    if(!yelling.load("Sound/OldMan/yelling.mp3")) {
        LOG_ERROR << "Loading yelling sound failed";
    } else {
        LOG_NOTICE << "Yelling sound loaded";
        yelling.setLoop(true);
    }

    rain.setup();
    rain.setPosition(getGlobalCenter() + glm::vec3(-2.5, 4.5, 10.01)); // Put it right outside the room, not parenting because the orientation needs to stay the same for all of them
}

void OldMan::update(float deltaTime) {
    Room::update(deltaTime);

    // Snoring gets louder as the player gets closer to the dude (+8 to account for room size)
    snoring.setVolume((muffled() ? 0.3 : 1.0) * ofClamp((initialDistance + 8) * 2 / glm::distance2(player.getPosition(), guy.getGlobalPosition()), 0.001, 1));

    if(inProgress || (!eventTriggered && isInside(player)))
        event();
}

void OldMan::draw() const {
    lightShader.begin();
    setLightUniforms();

    Room::draw();

    lightShader.end();

    rain.draw();
}

void OldMan::event() {
    switch(eventState) {
        case 0: 
            eventTriggered = true;
            inProgress = true;
            
            guy.playOnly(1, OF_LOOP_NONE); // get up
            
            snoring.stop();
            pleading.play();

            eventState++;
            break;
        case 1:
            if(pleading.isPlaying()) return; // Wait for guy to finish talking

            yelling.play();

            if(guy.getAnimation(1).isFinished() && !guy.getAnimation(2).isPlaying())
                guy.playOnly(2, OF_LOOP_NORMAL); // idle

            eventState++;
        case 2:
            if(isInside(player) || !(distance2(player.getPosition(), mainDoor->getGlobalPosition()) > 9.0f)) return;
            
            mainDoor->setOpen(false);
            mainDoor->lock();
            
            inProgress = false;
            
            yelling.setLoop(false);
            snoring.play();
            
            eventState++;
            break;
    }
}