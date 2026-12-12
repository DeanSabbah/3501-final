#include "Building/room.h"

BritishRoom::BritishRoom(const Player& player, float width, float length, const glm::vec2&position) : EventRoom(player, true, width, length, position) {}
BritishRoom::BritishRoom(const Player& player, const glm::vec2& position) : BritishRoom(player, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, position){}

void BritishRoom::setup() {
    LOG_NOTICE << "Setting up room";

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
        LOG_ERROR << "Failed to load light shader";
    } else {
        LOG_NOTICE << "Light Shader loaded";
    }

    if(!guy.load("models/British/brit.glb")) {
        LOG_ERROR << "Loading guy model failed";
    } else {
        LOG_NOTICE << "Guy model loaded";
        LOG_NOTICE << "Guy model animation count: " << guy.getAnimationCount();
        guy.setScaleNormalization(false);
        guy.disableMaterials();
    }
    guy.setParent(*this);
    guy.setPosition(getCenter() + glm::vec3(-5, 0, -3));
    guy.setRotation(0, 180, 0, 0, 1);
    guy.setScale(1.4, 1.4, 1.4);
    addObject(&guy);

    if(!radio.load("models/British/radio on cabinet.glb")) {
        LOG_ERROR << "Loading radio model failed";
    } else {
        LOG_NOTICE << "Radio model loaded";
        radio.setScaleNormalization(false);
        radio.disableMaterials();
    }
    radio.setParent(*this);
    radio.setPosition({1, 0, 5});
    radio.setRotation(0, 90, 1, 0, 0);
    radio.setOrientation(glm::angleAxis(glm::radians(-90.0f),  glm::vec3(0, 1, 0)));
    addObject(&radio);

    initialDistance = glm::distance(player.getPosition(), radio.getGlobalPosition());

    if(!table.load("models/British/Full table set.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Table set model loaded";
        table.setScaleNormalization(false);
        table.disableMaterials();
    }
    table.setParent(*this);
    table.setPosition(getCenter() + glm::vec3(0, 0.01, 0));
    table.setRotation(0, 180, 0, 0, 1);
    table.setOrientation(glm::angleAxis(glm::radians(90.0f),  glm::vec3(0, 1, 0)));
    table.setScale(0.018); // Dude's tableware is for titans 😭
    addObject(&table);

    if(!light.load("models/British/ceiling_light.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Ceiling light model loaded";
        light.setScaleNormalization(false);
    }

    light.setParent(*this);
    light.setPosition(getCenter() + glm::vec3(0, DEFAULT_ROOM_HEIGHT - 0.25, 0));
    light.setRotation(0, 180, 0, 0, 1); // Turn rightside up
    light.setScale(0.01);
    addObject(&light);

    jackPlane.setParent(*this);
    jackPlane.setHeight(2);
    jackPlane.setWidth(3.26);
    jackPlane.setPosition(getCenter() + glm::vec3(4.999, 2, 0));
    jackPlane.setOrientation(glm::angleAxis(glm::radians(90.0f),  glm::vec3(0, 1, 0)));

    if(!music.load("Sound/British/music.ogx")) {
        LOG_ERROR << "Loading music sound failed";
    } else {
        LOG_NOTICE << "Music sound loaded";
        music.setLoop(true);
        music.play();
    }
    if(!mind.load("Sound/British/mind.mp3")) {
        LOG_ERROR << "Loading music sound failed";
    } else {
        LOG_NOTICE << "Mind sound loaded";
    }
    if(!wanker.load("Sound/British/wanker.mp3")) {
        LOG_ERROR << "Loading music sound failed";
    } else {
        LOG_NOTICE << "Wanker sound loaded";
    }

    rain.setup();
    rain.setPosition(getGlobalCenter() + glm::vec3(0, 4.5, -10.01)); // Put it right outside the room, not parenting because the orientation needs to stay the same for all of them
}

void BritishRoom::update(float deltaTime) {
    Room::update(deltaTime);
    rain.update(deltaTime);
    // Music gets louder as the player gets closer to the dude (+5 to account for room size)
    music.setVolume((muffled() ? 0.015 : 0.25) * ofClamp((initialDistance + 5) * 2 / glm::distance2(player.getPosition(), radio.getGlobalPosition()), 0.001, 1));

    if(!setShader && (isInside(player) || (mainDoor->isOpen() && glm::distance2(mainDoor->getGlobalPosition(), player.getPosition()) < 2.5 * 2.5))) {
        LOG_NOTICE << "Setting player shader";
        setPlayerShader(lightShader);
        setShader = true;
    } else if(setShader && (!isInside(player) && !(mainDoor->isOpen() || glm::distance2(mainDoor->getGlobalPosition(), player.getPosition()) < 2.5 * 2.5))) {
        LOG_NOTICE << "Reseting player shader";
        resetPlayerShader();
        setShader = false;
    }

    if(move) {
        guy.setPosition(guy.getPosition() + normalize(targetPos - guy.getPosition()) * speed * deltaTime);
        if(glm::distance(guy.getPosition(), targetPos) < 0.01) {
            guy.setPosition(targetPos);
            move = false;
        }
    }

    if(inProgress || (!eventTriggered && isInside(player) && glm::distance2(player.getPosition(), mainDoor->getGlobalPosition()) > 5))
        event();
}

void BritishRoom::draw() const {
    lightShader.begin();
    setLightUniforms();

    jack.bind();
    jackPlane.draw();
    jack.unbind();

    Room::draw();

    lightShader.end();

    rain.draw();
}

// Called by Room::draw() too, so walls and doors get these before they're drawn
void BritishRoom::setLightUniforms() const {
    Room::setLightUniforms();
    lightShader.setUniform3f("ceilingLightPos", light.getGlobalPosition());
    lightShader.setUniform3f("ceilingLightColor", ofColor::lightYellow);
    lightShader.setUniformMatrix4f("roomInverse", glm::inverse(getGlobalTransformMatrix()));
    lightShader.setUniform3f("roomSize", glm::vec3(width, height, length));
}

void BritishRoom::event() {
    switch(eventState) {
        case 0:
            LOG_NOTICE << "Event triggered";
            eventTriggered = true;
            inProgress = true;

            LOG_VERBOSE << "Starting walking animation";
            guy.getAnimation(3).setLoopState(OF_LOOP_NORMAL);
            guy.getAnimation(3).play();
            guy.lookAt(getGlobalTransformMatrix() * glm::vec4(targetPos, 1.0f));
            move = true;

            LOG_VERBOSE << "Freezing player movement";
            setPlayerFreeze(true);

            eventState++;
            break;
        case 1:
            if(move) return; // Wait for guy to stop moving

            guy.lookAt(player.getPosition() * glm::vec3(1, 0, 1));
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
            const glm::vec3 target = getGlobalTransformMatrix() * glm::vec4(playerTarget, 1.0);
            glm::vec3 pos = player.getPosition() + (target - player.getPosition()) * speed * GameClock::delta;
            movePlayer(pos);
            if(glm::distance(player.getPosition(), target) < 0.1) {
                LOG_NOTICE << "Event complete";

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