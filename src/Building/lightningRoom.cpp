#include "Building/room.h"

LightningRoom::LightningRoom(const Player& player, float width, float length, const glm::vec2& position) : EventRoom(player, true, width, length, position) {}
LightningRoom::LightningRoom(const Player& player, const glm::vec2& position) : LightningRoom(player, DEFAULT_ROOM_WIDTH, DEFAULT_ROOM_LENGTH, position) {}

LightningRoom::~LightningRoom() {
    delete silhouette;
}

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
 
    if(!radioCabinet.load("models/British/radio on cabinet.glb")) {
        LOG_ERROR << "Loading radio model failed";
    } else {
        LOG_NOTICE << "Radio model loaded";
        radioCabinet.setScaleNormalization(false);
        radioCabinet.disableMaterials();
    }
    radioCabinet.setParent(*this);
    radioCabinet.setPosition({1, 0, length + modelSpacing});
    radioCabinet.setRotation(0, 90, 1, 0, 0); // Turn rightside up
    radioCabinet.setOrientation(glm::angleAxis(glm::radians(-90.0f),  glm::vec3(0, 1, 0)));
    addObject(&radioCabinet);


    if(!tableSet.load("models/British/Full table set.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Table set model loaded";
        tableSet.setScaleNormalization(false);
        tableSet.disableMaterials();
    }
    tableSet.setParent(*this);
    tableSet.setPosition(glm::vec3(9, 0.01, length + 2 * modelSpacing));
    tableSet.setRotation(0, 180, 0, 0, 1); // Turn rightside up
    tableSet.setScale(0.018); // Dude's tableware is for titans 😭
    addObject(&tableSet);

    // TODO: Add more models

    if(!tub.load("models/Crying/bodyBath.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Table set model loaded";
        tub.setScaleNormalization(false);
        tub.disableMaterials();
        tub.setRotation(0, 180, 0, 0, 1);
    }
    tub.setParent(*this);
    tub.setPosition(glm::vec3(1, 0.1, length + 3 * modelSpacing));
    tub.setScale(0.5);
    addObject(&tub);

    if(!toilet.load("models/Crying/toilet.glb")) {
        LOG_ERROR << "Loading table set model failed";
    } else {
        LOG_NOTICE << "Table set model loaded";
        toilet.setScaleNormalization(false);
        toilet.disableMaterials();
    }
    toilet.setParent(*this);
    toilet.setPosition(glm::vec3(9, 0.01, length + 4 * modelSpacing));
    toilet.setRotation(0, -90, 1, 0, 0);
    toilet.setOrientation(glm::angleAxis(glm::radians(-90.0f), glm::vec3(0, 1, 0)));
    addObject(&toilet);


    if(!thunder.load("Sound/Lightning/soundmarker33-thunder-clap-trimmed.mp3")) LOG_ERROR << "Thunder sound failed to load";
    else LOG_NOTICE << "Thunder sound loaded";
    thunder.setMultiPlay(true);
    thunder.setVolume(0.75);

    silhouette = new Silhouette(player);
    silhouette->setParent(*this);
    silhouette->setup(); // Before setPosition, since setup raises the silhouette 4.5 units (above this room's ceiling)
    silhouette->setPosition(getCenter() + glm::vec3(0, 2.5, length/2 + 2));
    silhouette->setTarget(silhouette->getGlobalPosition()); // NOTE: This might need to be in world space, we'll see


    rain.setup();
    rain.setPosition(getGlobalCenter() + glm::vec3(-2.5, 4.5, -10.01)); // Put it right outside the room, not parenting because the orientation needs to stay the same for all of them
    LOG_VERBOSE << "Setup complete";
}

void LightningRoom::update(float deltaTime) {
    Room::update(deltaTime);
    silhouette->update(deltaTime); // Particle systems aren't room objects

    if(inProgress || (!eventTriggered && isInside(player) && glm::distance2(player.getPosition(), mainDoor->getGlobalPosition()) > 10.0))
        event();

    // Ease the stretch in/out over a fixed time
    bool stretching = inProgress && eventState == STRETCH;
    if(stretching) stretchBlend = std::min(1.0f, stretchBlend + deltaTime / stretchInTime);
    else           stretchBlend = std::max(0.0f, stretchBlend - deltaTime / stretchOutTime);
}

void LightningRoom::draw() const {
    lightShader.begin();
    setLightUniforms();
    
    // Won't call Room::draw because models are only drawn when the event is active
    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    floorTexture.bind();
    floorMesh.draw();
    floorTexture.unbind();

    ceilingTexture.bind();
    ceilingMesh.draw();
    ceilingTexture.unbind();

    wallTexture.bind();
    wallMesh.draw();
    wallTexture.unbind();
    ofPopMatrix();

    for(auto d : doors) d->draw();

    lightShader.end(); // Need to end here because silhouette has it's own shaders

    // Event based drawing for this room
    switch(eventState) {
        case STRETCH: {
            lightShader.begin();
            setLightUniforms();
            // Objects are parented to the room, so their draw() already applies the room's transform.
            // Only add the offset here: room-local z turned into a world direction (w = 0 ignores the room's translation)
            glm::vec3 worldOffset = glm::vec3(getGlobalTransformMatrix() * glm::vec4(0, 0, -fmod(moveDiff * modelMoveMultiplier, length + modelSpacing), 0));
            ofPushMatrix();
            ofTranslate(worldOffset);
            for(auto o : roomObjects) o->draw();
            ofPopMatrix();
            lightShader.end();
        } break;
        case LIGHTNING:
            if(GameClock::time < lightningTimer + lightningLength - 0.3 - lightningFade) silhouette->draw(); // Hide once the white starts fading
        break;
        default: break;
    }

    rain.draw();
}

glm::vec3 LightningRoom::getWindowGlobalPosition() const {
    return glm::vec3(getGlobalTransformMatrix() * glm::vec4(width / 2.0f, 2.0f, length, 1.0f));
}

void LightningRoom::setStretchUniforms() const {
    glm::vec4 clip = player.getModelViewProjectionMatrix() * glm::vec4(getWindowGlobalPosition(), 1.0f);

    glm::vec2 windowUV(0.5f);
    float onScreen = 0.0f;
    if(clip.w > 0.001) {
        glm::vec2 ndc = glm::vec2(clip) / clip.w;
        windowUV = glm::vec2(ndc.x * 0.5f + 0.5f, 0.5f - ndc.y * 0.5f); // y down to match the fbo quad's uv (same as GrandHall sse)
        // Keep full strength a bit past the screen edge, then fade so it doesn't pop when the player looks away
        onScreen = 1.0f - glm::smoothstep(1.2f, 2.5f, glm::length(ndc));
    }

    float progress = glm::clamp(moveDiff / length, 0.0f, 1.0f);
    // Smoothstep the linear blend: rushes through the middle, but has no hard start/stop
    float ramp = glm::smoothstep(0.0f, 1.0f, stretchBlend);

    stretchSse.setUniform2f("windowUV", windowUV);
    stretchSse.setUniform1f("aspect", ofGetWidth() / (float)ofGetHeight());
    stretchSse.setUniform1f("strength", stretchStrength * ramp * onScreen);
    stretchSse.setUniform1f("progress", progress);
}

void LightningRoom::event() {
    switch(eventState) {
        case INITIAL: {
            inProgress = true;
            mainDoor->setOpen(false);
            mainDoor->lock();

            updateDebuff(debuff);

            eventState++;
            LOG_NOTICE << "Event started";

            setSseShader(&stretchSse, [this]() -> void { setStretchUniforms(); });
        } break;
        case STRETCH : {
            float startPos = mainDoor->getGlobalPosition().z; // Only need to track z axis movement
            moveDiff = abs(player.getPosition().z - startPos);

            auto viewDir = player.getLookAtDir();
            auto targetDir = normalize(getWindowGlobalPosition() - player.getGlobalPosition());

            float diff = 1.0 - dot(viewDir, targetDir);

            glm::vec3 nudgeDir = targetDir - viewDir;

            nudgePlayer(player.getLookAtDir() + nudgeDir * diff * nudgeStrength * GameClock::delta);

            if(moveDiff >= length - 1.5f) {
                eventState++;
                LOG_NOTICE << "Stretch step complete";
                setSseShader(&lightningSse, [this]() -> void {
                    lightningSse.setUniform1f("t", GameClock::time - lightningTimer);
                    lightningSse.setUniform1f("length", lightningLength - 0.3); // Add some space between strikes
                    lightningSse.setUniform1f("fade", lightningFade);
                    lightningSse.setUniform1i("sensitive", Globals::flashingSensitivity);
                });
            }
        } break;
        case LIGHTNING: {
            if(!silhouette->isActive()) silhouette->toggleActive();
            if(GameClock::time < lightningTimer + lightningLength) return; // Current strike still going
            if(strikeCount < strikes) {
                lightningStrike(GameClock::time);
                return;
            }

            eventState++;
            LOG_NOTICE << "Lightning step complete";
        } break;
        case COMPLETE: {
            mainDoor->unlock();
            mainDoor->setOpen(true);

            silhouette->toggleActive(); // Deactivate
            setSseShader(nullptr, []() -> void {}); // Reset sse shader

            updateDebuff(1.0); // Default value

            inProgress = false;
            eventState++;
            LOG_NOTICE << "Event complete";
        } break;
        default: {
            LOG_ERROR << "Invalid event state";
        } break;
    }
}