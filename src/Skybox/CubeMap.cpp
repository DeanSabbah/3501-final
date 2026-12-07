#include "Skybox/CubeMap.h"

CubeMap::CubeMap(const std::string& folder, float _size) : size(_size) {
    setup();
}

void CubeMap::setup() {
    ofLogNotice("CubeMap") << "Setting up CubeMap skybox";
    makeMesh();

    if(!skyShader.load("shaders/skybox/light"))
        ofLogError("CubeMap") << "Light shader failed to load";

    ofDisableArbTex();
    if(!ofLoadImage(skyTex, "textures/Skybox/Full_Moon_Night_6x1.png"))
        ofLogError("CubeMap") << "Skybox texture failed to load";
    skyTex.setTextureWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
}

void CubeMap::draw() const {
    skyShader.begin();
    skyTex.bind();
    skyMesh.draw();
    skyTex.unbind();
    skyShader.end();
}

// Shouldn't really need normals or anything
// Might need to add them if I add assets like trees or smt tho
void CubeMap::addFace(glm::vec3 tl, glm::vec3 tr, glm::vec3 bl, glm::vec3 br, int faceIndex) {
    const float u0 = faceIndex / 6.0f, u1 = (faceIndex + 1) / 6.0f;
    const auto start = skyMesh.getNumVertices();

    skyMesh.addVertex(tl); skyMesh.addTexCoord({u0, 0});
    skyMesh.addVertex(tr); skyMesh.addTexCoord({u1, 0});
    skyMesh.addVertex(bl); skyMesh.addTexCoord({u0, 1});
    skyMesh.addVertex(br); skyMesh.addTexCoord({u1, 1});

    skyMesh.addTriangle(start, start + 1, start + 2);
    skyMesh.addTriangle(start + 1, start + 3, start + 2);
}

void CubeMap::makeMesh() {
    skyMesh.clear();
    skyMesh.setMode(OF_PRIMITIVE_TRIANGLES);

    const float h = size / 2, top = size, bot = -0.0001;
    // Treating -Z as "front"

    // right (+X): looking at +X, your right hand points to +Z
    addFace({ h, top, -h}, { h, top,  h}, { h, bot, -h}, { h, bot,  h}, 0);
    // left (-X): your right hand points to -Z
    addFace({-h, top,  h}, {-h, top, -h}, {-h, bot,  h}, {-h, bot, -h}, 1);
    // top: face front and tilt your head up; the front wall is at the bottom of the image
    addFace({-h, top,  h}, { h, top,  h}, {-h, top, -h}, { h, top, -h}, 2);
    // bottom: face front and tilt your head down; the front wall is at the top of the image
    addFace({-h, bot, -h}, { h, bot, -h}, {-h, bot,  h}, { h, bot,  h}, 3);
    // front (-Z): your right hand points to +X
    addFace({-h, top, -h}, { h, top, -h}, {-h, bot, -h}, { h, bot, -h}, 4);
    // back (+Z): your right hand points to -X
    addFace({ h, top,  h}, {-h, top,  h}, { h, bot,  h}, {-h, bot,  h}, 5);
}