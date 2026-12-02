#include "Levels/Level.h"

WorldLevel::WorldLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel), silhouette(_player) {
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
        ofLogNotice() << "pos "      << lightShader.getAttributeLocation("position");
        ofLogNotice() << "normal "   << lightShader.getAttributeLocation("normal");
        ofLogNotice() << "texcoord " << lightShader.getAttributeLocation("texcoord");
    }

    player.setShader(lightShader);
    
    silhouette.setup();
    silhouette.setPosition(0, 3, -30);
    // silhouette.toggleActive();

    ofLogNotice("WorldLevel") << "WorldLevel setup complete.";
}

void WorldLevel::update(float deltaTime) {
    player.update(deltaTime);
    silhouette.update(deltaTime);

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

    lightShader.setUniform3f("lightPos", glm::vec3(player.getFire().getGlobalPosition()));
    lightShader.setUniform3f("viewPos", player.getGlobalPosition());

    for(int i = 0; i < spheres.size(); i++) {
        lightShader.setUniformMatrix4f("worldMatrix", spheres[i]->getGlobalTransformMatrix());
        lightShader.setUniform3f("objectColor", ofColor::fromHsb((i * 10) % 255, 255, 255));
        spheres[i]->draw();
        lightShader.setUniform3f("objectColor", ofColor::black);
    }

    lightShader.setUniformMatrix4f("worldMatrix", player.getGlobalTransformMatrix());
    player.draw();

    lightShader.end();

    // Particle Systems
    silhouette.draw();
    player.getFire().draw();

    player.end();
}

void WorldLevel::exit() {
    ofLogVerbose("WorldLevel") << "Exiting WorldLevel and cleaning up resources.";

    for (auto sphere : spheres) {
        delete sphere;
    }
    spheres.clear();
}