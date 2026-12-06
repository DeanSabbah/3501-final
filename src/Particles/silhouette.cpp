#include "Particles/particleSystem.h"

Silhouette::Silhouette(const ofCamera& player) : ParticleSystem(1000, 3, 1, "textures/Particles/silhouette/smoke.png", "shaders/silhouette/particle"), player(player) {}

void Silhouette::setup() {
    ofLogNotice("Silhouette") << "Setting up silhouette particle system.";
    ParticleSystem::setup();
    ofLogNotice("Silhouette") << "Silhouette particle system setup complete.";
    if(!ofLoadImage(face, "textures/silhouette/face.png")) {
        ofLogError("Silhouette") << "Failed to load face texture";
    } else {
        ofLogNotice("Silhouette") << "Face texture loaded successfully";
    }
    if(!faceShader.load("shaders/silhouette/face.vert", "shaders/silhouette/face.frag")) {
        ofLogError("Silhouette") << "Failed to load face shader";
    } else {
        ofLogNotice("Silhouette") << "Face shader loaded successfully";
    }
    setScale(1.5f);
    setPosition(getPosition() + glm::vec3(0, 3 * getScale().x, 0));
    facePlane.set(1.5f, 1.5f, 10, 10);
}

void Silhouette::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto dir = circle_sample(getScale().x, 3.0f);
        dir.y = -dir.y; // Flip the y direction to make particles go downwards
        positions[i] = glm::vec3(0);
        normals[i] = dir*2*length(dir);
        ids[i] = i;
        phases[i] = ofRandom(0, phase);
    }
}

void Silhouette::update(float deltaTime) {
    if(!active) return; // Don't update if not active

    // Get target
    glm::vec3 target = player.getPosition();
    target.y = getPosition().y; // Keep the silhouette at a fixed height

    // Move the silhouette towards the player
    setGlobalPosition(getGlobalPosition() + normalize(target - getGlobalPosition()) * speed * deltaTime);
    setOrientation(glm::quatLookAt(normalize(target - getGlobalPosition()), glm::vec3(0, 1, 0)));

    // Move the face with the silhouette
    facePlane.setPosition(getGlobalPosition() - glm::vec3(0.0f, 1.0f, 0.0f));
    // Face is always looking directly at plater, even when the player is inside it
    facePlane.setGlobalOrientation(quatLookAt(normalize(player.getPosition() - getGlobalPosition()), glm::vec3(0, 1, 0)));
}

void Silhouette::draw() const {
    if (!active) return; // Don't draw if not active
    glEnable(GL_DEPTH_TEST);

    shader.begin();

    shader.setUniform1f("pSize", particleSize * getScale().x);
    shader.setUniform1f("t", GameClock::time);
    shader.setUniform1f("phaseLen", phase);
    shader.setUniformTexture("texture0", tex.getTexture(), 1);

    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    ParticleSystem::draw();
    ofPopMatrix();

    shader.end();

    // ofEnableBlendMode(OF_BLENDMODE_ALPHA);
    faceShader.begin();

    face.bind();
    facePlane.draw();
    face.unbind();

    faceShader.end();
    // ofDisableBlendMode();
}