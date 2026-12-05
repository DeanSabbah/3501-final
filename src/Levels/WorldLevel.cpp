#include "Levels/Level.h"
#include "ofVectorMath.h"
#include "vector_float3.hpp"
#include <limits>

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), silhouette(_player) {
    //setup();
}

void WorldLevel::setup() {
    ofLogNotice("WorldLevel") << "Setting up WorldLevel.";
    ofHideCursor();

    player.setShader(lightShader);
    player.resetTransform();
    player.setPosition(0, 2, 0);
    // player.setOrientation(glm::quat(1, 0, 0, 0));
    player.setIsColliding(std::bind(&WorldLevel::checkRoomCollision, this, std::placeholders::_1));

    for(int i = 0; i < 100; i++) {
        ofSpherePrimitive* sphere = new ofSpherePrimitive();

        // ofLogVerbose("WorldLevel") << "Shere Attributes: \n"
        //     << "Has normals: " << sphere->getMesh().hasNormals() << "\n"
        //     << "Has texcoords: " << sphere->getMesh().hasTexCoords() << "\n"
        //     << "Has colors: " << sphere->getMesh().hasColors() << "\n";

        sphere->setRadius(1.0f);
        sphere->setPosition(ofRandom(-50, 50), ofRandom(0, 50), ofRandom(-50, 50));
        spheres.push_back(sphere);
    }

    if(!lightShader.load("shaders/fire/light")) {
        ofLogError("WorldLevel") << "Failed to load level light shader";
    } else {
        ofLogVerbose("WorldLevel") << "Level light shader loaded successfully";
        ofLogVerbose("WorldLevel") << "pos "      << lightShader.getAttributeLocation("position");
        ofLogVerbose("WorldLevel") << "normal "   << lightShader.getAttributeLocation("normal");
        ofLogVerbose("WorldLevel") << "texcoord " << lightShader.getAttributeLocation("texcoord");
    }

    ofLogVerbose("WorldLevel") << "Starting player closest door distance: " << player.getClosestDoorDistance();

    silhouette.setup();
    silhouette.setPosition(0, 3, -30);
    // silhouette.toggleActive();

    rooms.push_back(new Entryway(player,  glm::vec2(-2.5f, -5.0f))); // Should be centered on the origin
    rooms.push_back(new TestRoom(player, true,  glm::vec2(-15.0f, -15.0f)));

    ofLogNotice("WorldLevel") << "WorldLevel setup complete.";
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
    silhouette.update(deltaTime);

    // ofLogVerbose() << "Fire position: " << player.getFire().getGlobalPosition();

    player.setClosestDoorDistance(std::numeric_limits<float>::max());

    for (Room* r : rooms) {
        r->update(deltaTime);
        for(Door*d : r->getDoors()) {   
            float dist = glm::distance2(player.getPosition(), d->getGlobalPosition());
            
            if(dist < player.getClosestDoorDistance()) {
                player.setClosestDoorDistance(dist);
                
                if(dist <= player.getActionRange()) {
                    // ofLogVerbose("WorldLevel") << "Player is near a door at position: " << d->getGlobalPosition().x << ", " << d->getGlobalPosition().z;
                    player.setAction([d]() {
                        d->setOpen(!d->isOpen());
                    });
                    player.setDoorState(!d->isOpen());
                }
            }
        }
    }

    // TODO: Make this work when the silhouette is in the final room class
    // Game ends when player gets caught by the silhouette
    if(silhouette.isActive() && length2(player.getPosition() * glm::vec3(1, 0, 1) - silhouette.getPosition() * glm::vec3(1, 0, 1)) < 0.2f) {
        // Game over
        selectLevel(2);
    }
}

void WorldLevel::draw() {
    player.begin();

    lightShader.begin();

    lightShader.setUniform1f("t", GameClock::time);
    lightShader.setUniform1f("lightRadius", 35.0f);

    lightShader.setUniform3f("lightColor", ofColor::lightGoldenRodYellow);
    lightShader.setUniform3f("objectColor", ofColor::black);

    lightShader.setUniformMatrix4f("viewMatrix", player.getModelViewMatrix());
	lightShader.setUniformMatrix4f("modelViewProjectionMatrix", player.getModelViewProjectionMatrix());
    lightShader.setUniformMatrix4f("projectionMatrix", player.getProjectionMatrix());

    lightShader.setUniform3f("lightPos", player.getFire().getGlobalPosition());
    lightShader.setUniform3f("viewPos", player.getGlobalPosition());

    for(int i = 0; i < spheres.size(); i++) {
        lightShader.setUniformMatrix4f("worldMatrix", spheres[i]->getGlobalTransformMatrix());
        lightShader.setUniform3f("objectColor", ofColor::fromHsb((i * 10) % 255, 255, 255));
        spheres[i]->draw();
        lightShader.setUniform3f("objectColor", ofColor::black);
    }

    lightShader.setUniformMatrix4f("worldMatrix", player.getGlobalTransformMatrix());
    player.draw();

    for (Room* r : rooms) {
        lightShader.setUniformMatrix4f("worldMatrix", r->getGlobalTransformMatrix());
        r->draw();
        // TODO: Draw doors in room draw function after light shader for rooms is set up
        // lightShader.setUniformMatrix4f("worldMatrix", r->getMainDoor()->getGlobalTransformMatrix());
        // r->getMainDoor()->draw();
        for(Door* d : r->getDoors()) {
            lightShader.setUniformMatrix4f("worldMatrix", d->getGlobalTransformMatrix());
            d->draw();
        }
    }

    lightShader.end();

    // Particle Systems
    silhouette.draw();
    player.getFire().draw();

    if (player.getAction()) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(ofColor::white);

        const glm::vec3 camPos = player.getGlobalPosition();
        const glm::vec3 forward = glm::normalize(player.getqForward());
        const glm::vec3 up = glm::normalize(player.getqUp());
        const glm::vec3 right = glm::normalize(player.getqSide());

        // 2.5 units in front of camera, slightly down from eye level
        const glm::vec3 promptPos = camPos + forward * 2.5f - up * 0.35f - right * 0.25f;

        ofDrawBitmapString((player.getDoorState() ? "Press E to open door" : "Press E to close door"),
                        promptPos.x, promptPos.y, promptPos.z);

        ofPopStyle();
        ofEnableDepthTest();
    }

    player.end();
}

void WorldLevel::exit() {
    ofLogVerbose("WorldLevel") << "Exiting WorldLevel and cleaning up resources.";

    for (auto sphere : spheres) {
        delete sphere;
    }

    spheres.clear();

    for( auto room : rooms) {
        delete room;
    }

    rooms.clear();
}

bool WorldLevel::checkRoomCollision(const glm::vec3& other) {
    for (const Room* r : rooms) {
        if (distance2(other, r->getPosition() + glm::vec3(r->getWidth() / 2.0f, 0.0f, r->getLength() / 2.0f)) < r->getWidth() * r->getLength() + r->getMainDoor()->getWidth() && r->isColliding(other)) {
            ofLogVerbose("WorldLevel") << "Collision detected with room at position: " << r->getPosition().x << ", " << r->getPosition().z;
            ofLogVerbose("WorldLevel") << "Player position: " << other.x << ", " << other.z;
            return true;
        }
    }
    return false;
}