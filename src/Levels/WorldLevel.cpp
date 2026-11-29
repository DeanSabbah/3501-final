#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), fire() {
    //setup();
    ofLogNotice("WorldLevel") << "WorldLevel created.";
}

void WorldLevel::setup() {
    ofLogNotice("WorldLevel") << "Setting up WorldLevel.";
    ofHideCursor();

    for(int i = 0; i < 100; i++) {
        ofSpherePrimitive* sphere = new ofSpherePrimitive();
        sphere->setRadius(1.0f);
        sphere->setPosition(ofRandom(-50, 50), ofRandom(0, 50), ofRandom(-50, 50));
        spheres.push_back(sphere);
    }
    fire.setup();
    fire.setPosition(player.getPosition() + glm::vec3(3, 0, 0));
    fire.setScale(10);
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
    fire.update(deltaTime);
}

void WorldLevel::draw() {
    player.begin();

    for(int i = 0; i < spheres.size(); i++) {
        ofPushStyle();
        ofSetColor(ofColor::fromHsb((i * 10) % 255, 255, 255)); // Color based on index
        spheres[i]->draw();
        ofPopStyle();
    }

    player.draw();
    fire.draw();

    player.end();
}

void WorldLevel::exit() {
    for (auto sphere : spheres) {
        delete sphere;
    }
    spheres.clear();
}