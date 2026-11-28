#include "Building/room.h"

Room::Room(float _width, float _length, glm::vec2 _position, ofTexture _wallTexture, ofTexture _floorTexture, ofTexture _ceilingTexture) : width(_width), length(_length), position(_position), wallTexture(_wallTexture), floorTexture(_floorTexture), ceilingTexture(_ceilingTexture) {
    generateQuads();
}

void Room::generateQuads() {
    floorMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    ceilingMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);
    wallMesh.setMode(ofPrimitiveMode::OF_PRIMITIVE_TRIANGLES);

    // Floor mesh
    float floorRepeatU = width / std::max(1.0f, static_cast<float>(floorTexture.getWidth()));
    float floorRepeatV = length / std::max(1.0f, static_cast<float>(floorTexture.getHeight()));

    floorMesh.addVertex(glm::vec3(position.x, 0.0f, position.y));
    floorMesh.addVertex(glm::vec3(position.x + width, 0.0f, position.y));
    floorMesh.addVertex(glm::vec3(position.x + width, 0.0f, position.y + length));
    floorMesh.addVertex(glm::vec3(position.x, 0.0f, position.y + length));

    floorMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    floorMesh.addTexCoord(glm::vec2(floorRepeatU, 0.0f));
    floorMesh.addTexCoord(glm::vec2(floorRepeatU, floorRepeatV));
    floorMesh.addTexCoord(glm::vec2(0.0f, floorRepeatV));

    floorMesh.addTriangle(0, 1, 2);
    floorMesh.addTriangle(0, 2, 3);

    // Ceiling mesh
    float ceilingRepeatU = width / std::max(1.0f, static_cast<float>(ceilingTexture.getWidth()));
    float ceilingRepeatV = length / std::max(1.0f, static_cast<float>(ceilingTexture.getHeight()));

    ceilingMesh.addVertex(glm::vec3(position.x, height, position.y));
    ceilingMesh.addVertex(glm::vec3(position.x + width, height, position.y));
    ceilingMesh.addVertex(glm::vec3(position.x + width, height, position.y + length));
    ceilingMesh.addVertex(glm::vec3(position.x, height, position.y + length));

    ceilingMesh.addTexCoord(glm::vec2(0.0f, 0.0f));
    ceilingMesh.addTexCoord(glm::vec2(ceilingRepeatU, 0.0f));
    ceilingMesh.addTexCoord(glm::vec2(ceilingRepeatU, ceilingRepeatV));
    ceilingMesh.addTexCoord(glm::vec2(0.0f, ceilingRepeatV));

    ceilingMesh.addTriangle(0, 1, 2);
    ceilingMesh.addTriangle(0, 2, 3);

    // Wall meshes
    const float wallTextureWidth = std::max(1.0f, static_cast<float>(wallTexture.getWidth()));
    const float wallTextureHeight = std::max(1.0f, static_cast<float>(wallTexture.getHeight()));

    for (int i = 0; i < 4; ++i) {
        glm::vec3 v1, v2, v3, v4;
        float wallWorldWidth;

        switch (i) {
            case 0: // Front wall
                v1 = glm::vec3(position.x, 0.0f, position.y);
                v2 = glm::vec3(position.x + width, 0.0f, position.y);
                v3 = glm::vec3(position.x + width, height, position.y);
                v4 = glm::vec3(position.x, height, position.y);
                wallWorldWidth = width;
                break;
            case 1: // Right wall
                v1 = glm::vec3(position.x + width, 0.0f, position.y);
                v2 = glm::vec3(position.x + width, 0.0f, position.y + length);
                v3 = glm::vec3(position.x + width, height, position.y + length);
                v4 = glm::vec3(position.x + width, height, position.y);
                wallWorldWidth = length;
                break;
            case 2: // Back wall
                v1 = glm::vec3(position.x + width, 0.0f, position.y + length);
                v2 = glm::vec3(position.x, 0.0f, position.y + length);
                v3 = glm::vec3(position.x, height, position.y + length);
                v4 = glm::vec3(position.x + width, height, position.y + length);
                wallWorldWidth = width;
                break;
            default: // Left wall
                v1 = glm::vec3(position.x, 0.0f, position.y + length);
                v2 = glm::vec3(position.x, 0.0f, position.y);
                v3 = glm::vec3(position.x, height, position.y);
                v4 = glm::vec3(position.x, height, position.y + length);
                wallWorldWidth = length;
                break;
        }

        const int baseIndex = wallMesh.getNumVertices();
        const float repeatU = wallWorldWidth / wallTextureWidth;
        const float repeatV = height / wallTextureHeight;

        wallMesh.addVertex(v1);
        wallMesh.addVertex(v2);
        wallMesh.addVertex(v3);
        wallMesh.addVertex(v4);

        wallMesh.addTexCoord(glm::vec2(0.0f, repeatV));
        wallMesh.addTexCoord(glm::vec2(repeatU, repeatV));
        wallMesh.addTexCoord(glm::vec2(repeatU, 0.0f));
        wallMesh.addTexCoord(glm::vec2(0.0f, 0.0f));

        wallMesh.addTriangle(baseIndex, baseIndex + 1, baseIndex + 2);
        wallMesh.addTriangle(baseIndex, baseIndex + 2, baseIndex + 3);
    }

    floorTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    ceilingTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
    wallTexture.setTextureWrap(GL_REPEAT, GL_REPEAT);
}

void Room::draw() {
    floorTexture.bind();
    floorMesh.draw();
    floorTexture.unbind();

    ceilingTexture.bind();
    ceilingMesh.draw();
    ceilingTexture.unbind();

    wallTexture.bind();
    wallMesh.draw();
    wallTexture.unbind();
}