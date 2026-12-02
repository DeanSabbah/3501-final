#include "Particles/particleSystem.h"

Silhouette::Silhouette(const ofCamera& cam) : ParticleSystem(1000, 3, 1, "textures/Particles/silhouette/smoke.png", "shaders/silhouette/particle", cam) {}

void Silhouette::setup() {
    ofLogNotice("Silhouette") << "Setting up silhouette particle system.";
    ParticleSystem::setup();
    ofLogNotice("Silhouette") << "Silhouette particle system setup complete.";
    if(!face.load("textures/silhouette/face.png")) {
        ofLogError("Silhouette") << "Failed to load face texture";
    } else {
        ofLogNotice("Silhouette") << "Face texture loaded successfully";
    }
    if(!faceShader.load("shaders/silhouette/face.vert", "shaders/silhouette/face.frag")) {
        ofLogError("Silhouette") << "Failed to load face shader";
    } else {
        ofLogNotice("Silhouette") << "Face shader loaded successfully";
    }
    facePlane.set(1.0f, 1.0f, 10, 10);
}

void Silhouette::generateParticles() {
    for (int i = 0; i < numParticles; i++) {
        auto dir = circle_sample(3.0f);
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
    glm::vec3 target = cam.getPosition();
    target.y = 3.0f; // Keep the silhouette at a fixed height

    // Move the silhouette towards the player
    setPosition(getPosition() + normalize(target - getPosition()) * speed * deltaTime);
    
    float yaw = std::atan2((target - getPosition()).x, (target - getPosition()).z);
    setOrientation(glm::angleAxis(yaw, glm::vec3(0.0f, 1.0f, 0.0f)));

    transform = glm::translate(glm::mat4(1.0f), getPosition());

    facePlane.setPosition(getPosition() - glm::vec3(0.0f, 1.0f, 0.0f));
    facePlane.setOrientation(getOrientationQuat());
}

void Silhouette::draw() const {
    if (!active) return; // Don't draw if not active
    glEnable(GL_DEPTH_TEST);

    shader.begin();

    shader.setUniform1f("pSize", particleSize * getScale().x);
    shader.setUniform1f("t", GameClock::time);
    shader.setUniform1f("phaseLen", phase);
    shader.setUniformTexture("texture0", tex.getTexture(), 1);

    shader.setUniformMatrix4f("MVP", cam.getModelViewProjectionMatrix() * transform);

    ParticleSystem::draw();

    shader.end();

    faceShader.begin();

    faceShader.setUniformMatrix4f("MVP", cam.getModelViewProjectionMatrix() *  facePlane.getGlobalTransformMatrix());
    faceShader.setUniformTexture("tex0", face.getTexture(), 0);
    
    facePlane.draw();

    faceShader.end();
}