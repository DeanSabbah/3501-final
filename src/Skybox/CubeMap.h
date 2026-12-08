#pragma once

#include <ofMain.h>

#include "Player/player.h"

const float DEFAULT_WORLD_SIZE = 100.0f;
const string DEFAULT_IMAGE_PATH = "textures/Skybox";

class CubeMap {
public:
    // faces order: right, left, top, bottom, front, back
    CubeMap(const Player& player, const std::string& folder = DEFAULT_IMAGE_PATH, float size = DEFAULT_WORLD_SIZE);

    void setup();

    void draw() const;
private:
    const float size;

    void addFace(glm::vec3 tl, glm::vec3 tr, glm::vec3 bl, glm::vec3 br, int faceIndex);
    void makeMesh();

    ofMesh skyMesh;
    ofTexture skyTex;
    ofShader skyShader;

    const Player& player;
};