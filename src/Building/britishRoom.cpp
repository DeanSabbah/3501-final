#include "Building/room.h"

BritishRoom::BritishRoom(const Player& player, float width, float length, glm::vec2 position) : EventRoom(player, true, width, length, position) {
    setup();
}
BritishRoom::BritishRoom(const Player& player, glm::vec2 position) : BritishRoom(player, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, position){}

void BritishRoom::setup() {
    ofLogNotice("BritishRoom") << "Setting up room";

    ofDisableArbTex();
    ofLoadImage(wallTexture, "textures/Rooms/British/medallion-stripe-wallpaper-169-mm-architextures.jpg");
    ofDisableArbTex();
    ofLoadImage(floorTexture, "textures/Rooms/British/wood_36_256_.png");
    ofDisableArbTex();
    ofLoadImage(ceilingTexture, "textures/Rooms/Hallway/Horror_Stone_13-512x512.png");
    ofLoadImage(jack, "textures/Rooms/British/1280px-Flag_of_the_United_Kingdom_(3-5).svg.png");

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);

    generateQuads();

    if(!lightShader.load("shaders/Rooms/British/light")) {
        ofLogError("BritishRoom") << "Failed to load light shader";
    } else {
        ofLogNotice("BritishRoom") << "Light Shader loaded";
    }
    if(!guy.load("models/British/brit.glb")) {
        ofLogError("BritishRoom") << "Loading guy model failed";
    } else {
        ofLogNotice("BritishRoom") << "Guy model loaded";
        ofLogNotice("BritishRoom") << "Guy model animation count: " << guy.getAnimationCount();
        guy.setScaleNormalization(false);
        guy.disableMaterials();
    }
    // Model positions are room-local: they're drawn under the room's transform, so they follow its rotation
    guyPos = getLocalCenter() + glm::vec3(-2.5, 0, -3);
    guy.setPosition(guyPos.x, guyPos.y, guyPos.z);
    guy.setRotation(0, 180, 0, 0, 1);
    guy.setRotation(1, -90, 0, 1, 0);
    guy.setScale(1.4, 1.4, 1.4);

    if(!radio.load("models/British/radio on cabinet.glb")) {
        ofLogError("BritishRoom") << "Loading radio model failed";
    } else {
        ofLogNotice("BritishRoom") << "Radio model loaded";
        radio.setScaleNormalization(false);
        radio.disableMaterials();
    }
    glm::vec3 pos = glm::vec3(1, 0, 5); // Against right wall
    radio.setPosition(pos.x, pos.y, pos.z);
    radio.setRotation(0, 90, 0, 0, -1);
    radio.setRotation(1, 90, 0, 1, 0);

    if(!table.load("models/British/Full table set.glb")) {
        ofLogError("BritishRoom") << "Loading table set model failed";
    } else {
        ofLogNotice("BritishRoom") << "Table set model loaded";
        table.setScaleNormalization(false);
        table.disableMaterials();
    }

    pos = getLocalCenter() + glm::vec3(0, 0.01, 0); // Middle of room
    table.setPosition(pos.x, pos.y, pos.z);
    table.setRotation(0, 180, 0, 0.001, 1);
    table.setRotation(1, 90, 0, 1, 0);
    table.setScale(0.018, 0.018, 0.018); // Dude's tableware is for titans 😭

    if(!light.load("models/British/ceiling_light.glb")) {
        ofLogError("BritishRoom") << "Loading table set model failed";
    } else {
        ofLogNotice("BritishRoom") << "Ceiling light model loaded";
        light.setScaleNormalization(false);
    }

    pos = getLocalCenter() + glm::vec3(0, DEFAULT_ROOM_HEIGHT - 0.25, 0);
    light.setPosition(pos.x, pos.y, pos.z);
    light.setRotation(0, 180, 0, 0, 1);
    light.setScale(0.01, 0.01, 0.01);

    jackPlane.setParent(*this);
    pos = getLocalCenter() + glm::vec3(4.999, 2, 0);
    jackPlane.setHeight(2);
    jackPlane.setWidth(3.26);
    jackPlane.setPosition(pos);
    jackPlane.setOrientation(glm::angleAxis(glm::radians(90.0f), glm::vec3(0, 1, 0)));

    if(!music.load("Sound/British/music.ogx")) {
        ofLogError("BritishRoom") << "Loading music sound failed";
    } else {
        ofLogNotice("BritishRoom") << "Music sound loaded";
        music.setLoop(true);
        music.play();
    }
    if(!mind.load("Sound/British/mind.mp3")) {
        ofLogError("BritishRoom") << "Loading music sound failed";
    } else {
        ofLogNotice("BritishRoom") << "Mind sound loaded";
    }
    if(!wanker.load("Sound/British/wanker.mp3")) {
        ofLogError("BritishRoom") << "Loading music sound failed";
    } else {
        ofLogNotice("BritishRoom") << "Wanker sound loaded";
    }
}

void BritishRoom::update(float deltaTime) {
    Room::update(deltaTime);

    guy.update();
    // Music gets louder as the player gets closer to the dude (+5 to account for room size)
    music.setVolume((muffled() ? 0.1 : 0.7) * ofClamp((initialDistance + 5) * 2 / glm::distance2(player.getPosition(), toWorld(radio.getPosition())), 0.001, 1));

    if(move) {
        guyPos = guyPos + normalize(targetPos - guyPos) * speed * deltaTime;
        if(glm::distance(guyPos, targetPos) < 0.01) {
            guyPos = targetPos;
            move = false;
        }
        guy.setPosition(guyPos.x, guyPos.y, guyPos.z); // Room-local, drawn under the room's transform
    }

    if(inProgress || (!eventTriggered && isInside(player) && glm::distance2(player.getPosition(), mainDoor->getGlobalPosition()) > 5))
        event();
}

void BritishRoom::draw() const {
    lightShader.begin();
    setLightUniforms();

    Room::draw();

    jack.bind();
    jackPlane.draw();
    jack.unbind();

    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    guy.drawFaces();
    radio.drawFaces();
    table.drawFaces();
    light.drawFaces();

    ofPopMatrix();

    lightShader.end();
}

// Called by Room::draw() too, so walls and doors get these before they're drawn
void BritishRoom::setLightUniforms() const {
    Room::setLightUniforms();
    lightShader.setUniform3f("ceilingLightPos", toWorld(light.getPosition()));
    lightShader.setUniform3f("ceilingLightColor", ofColor::lightYellow);
    lightShader.setUniformMatrix4f("roomInverse", glm::inverse(getGlobalTransformMatrix()));
    lightShader.setUniform3f("roomSize", glm::vec3(width, height, length));
}

void BritishRoom::guyLookAt(const glm::vec3& worldTarget) {
    // Work in room space: the guy's position and rotation are room-local
    const glm::vec3 d = guyPos - toLocal(worldTarget);
    if (d.x * d.x + d.z * d.z < 1e-6f) return; // Target is directly above/below him

    // Rotating by yaw around +Y turns +Z into (sin yaw, 0, cos yaw), so this assumes the model faces +Z.
    // If he ends up facing sideways or backwards, change the offset to 90, -90 or 180.
    const float forwardOffset = 0.0f;
    const float yaw = glm::degrees(std::atan2(d.x, d.z)) + forwardOffset;
    guy.setRotation(1, yaw, 0, 1, 0); // Slot 0 still undoes the loader's built-in flip
}

void BritishRoom::event() {
    switch(eventState) {
        case 0:
            ofLogNotice("BritishRoom") << "Event triggered";
            eventTriggered = true;
            inProgress = true;

            ofLogVerbose("BritishRoom") << "Starting walking animation";
            guy.getAnimation(3).setLoopState(OF_LOOP_NORMAL);
            guy.getAnimation(3).play();
            guyLookAt(toWorld(targetPos));
            move = true;

            ofLogVerbose("BritishRoom") << "Freezing player movement";
            setPlayerFreeze(true);

            eventState++;
            break;
        case 1:
            if(move) return; // Wait for guy to stop moving

            guyLookAt(player.getPosition());
            guy.stopAllAnimations();
            guy.getAnimation(0).setLoopState(OF_LOOP_NORMAL);
            guy.getAnimation(0).play();

            mind.play();

            eventState++;
            break;
        case 2:
            if(mind.isPlaying()) return; // Wait for guy to finish talking

            guy.stopAllAnimations();
            // Kick annimation
            guy.getAnimation(1).play();
            eventState++;
            break;
        case 3:
            const glm::vec3 target = toWorld(playerTarget);
            glm::vec3 pos = player.getPosition() + (target - player.getPosition()) * speed * GameClock::delta;
            movePlayer(pos);
            if(glm::distance(player.getPosition(), toWorld(playerTarget)) < 0.1) {
                ofLogNotice("BritishRoom") << "Event complete";

                wanker.play();
                mainDoor->setOpen(false);
                mainDoor->lock();
                setPlayerFreeze(false);
                inProgress = false;
                eventState++;
            }
            break;
    }

}