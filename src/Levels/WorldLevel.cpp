#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel) {
    //setup();
}

void WorldLevel::setup() {
    ofHideCursor();

    for(int i = 0; i < 100; i++) {
        ofSpherePrimitive* sphere = new ofSpherePrimitive();
        sphere->setRadius(1.0f);
        sphere->setPosition(ofRandom(-50, 50), ofRandom(-50, 50), ofRandom(-50, 50));
        spheres.push_back(sphere);
    }
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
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

    player.end();
}

void WorldLevel::exit() {
    for (auto sphere : spheres) {
        delete sphere;
    }
    spheres.clear();
}