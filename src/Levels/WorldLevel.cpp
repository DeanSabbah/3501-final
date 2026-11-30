#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel) {
    //setup();
}

void WorldLevel::setup() {
    ofHideCursor();

    for(int i = 0; i < 100; i++) {
        ofSpherePrimitive* sphere = new ofSpherePrimitive();
        sphere->setRadius(1.0f);
        sphere->setPosition(ofRandom(-50, 50), ofRandom(0, 50), ofRandom(-50, 50));
        spheres.push_back(sphere);
    }

    if(!lightShader.load("shaders/fire/light")) {
        ofLogError("WorldLevel") << "Failed to load level light shader";
    } else {
        ofLogVerbose("WorldLevel") << "Level light shader loaded successfully";
    }

    player.setShader(lightShader);

    ofLogNotice("WorldLevel") << "WorldLevel setup complete.";
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
}

void WorldLevel::draw() {
    player.begin();

    lightShader.begin();

    lightShader.setUniform1f("t", ofGetElapsedTimef());
    lightShader.setUniform1f("lightRadius", 25.0f);
    
    lightShader.setUniform3f("lightColor", ofColor::lightYellow);
    lightShader.setUniform3f("objectColor", ofColor::black);

    lightShader.setUniformMatrix4f("viewMatrix", player.getModelViewMatrix());
	lightShader.setUniformMatrix4f("modelViewProjectionMatrix", player.getModelViewProjectionMatrix());
    lightShader.setUniformMatrix4f("projectionMatrix", player.getProjectionMatrix());

    lightShader.setUniform3f("lightPos", player.getFire().getGlobalPosition());
    lightShader.setUniform3f("viewPos", player.getGlobalPosition());

    for(int i = 0; i < spheres.size(); i++) {
        ofPushStyle();
        ofSetColor(ofColor::fromHsb((i * 10) % 255, 255, 255));

        lightShader.setUniformMatrix4f("worldMatrix", spheres[i]->getGlobalTransformMatrix());
        lightShader.setUniform3f("objectColor", ofColor::fromHsb((i * 10) % 255, 255, 255));
        spheres[i]->draw();
        lightShader.setUniform3f("objectColor", ofColor::black);

        ofPopStyle();
    }

    // lightShader.setUniform3f("objectColor", ofColor::white);
    lightShader.setUniformMatrix4f("worldMatrix", player.getGlobalTransformMatrix());
    player.draw();

    lightShader.end();

    player.getFire().draw();

    player.end();
}

void WorldLevel::exit() {
    for (auto sphere : spheres) {
        delete sphere;
    }
    spheres.clear();
}