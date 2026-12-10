#include "Terrain/terrain.h"

Terrain::Terrain(const Player& _player, float _radius, float _minHeight, float _maxHeight, float _flatRadius, float _edgeLength)
    : radius(_radius), minHeight(_minHeight), maxHeight(_maxHeight), flatRadius(_flatRadius), edgeLength(_edgeLength), player(_player) {}

void Terrain::setup() {
    ofLogNotice("Terrain") << "Generating terrain with radius " << radius;
    generateMesh();
    ofLogNotice("Terrain") << "Terrain generated: " << mesh.getNumVertices() << " vertices, " << mesh.getNumIndices() / 3 << " triangles";

    if(!shader.load("shaders/terrain/light")) ofLogError("Terrain") << "Light shader failed to load";
    else ofLogNotice("Terrain") << "Light shader loaded";

    ofDisableArbTex(); // Normalised 0-1 coordinates and a sampler2D-compatible texture
    if(!ofLoadImage(texture, "textures/terrain/PSX_Seamless_ForestWildGround_128px.png")) ofLogError("Terrain") << "Texture failed to load";
    else {
        ofLogNotice("Terrain") << "Texture loaded";
        texture.setTextureWrap(GL_REPEAT, GL_REPEAT); // Texture coordinates go well past 1, so tile the texture
    }
}

void Terrain::update(float deltaTime) {}

void Terrain::draw() const {
    shader.begin();
    texture.bind();

    shader.setUniform1f("t", GameClock::time);
    shader.setUniform3f("lightPos", player.getFire().getGlobalPosition());
    shader.setUniform3f("viewPos", player.getGlobalPosition());
	shader.setUniform3f("lightColor", ofColor::lightGoldenRodYellow);
    shader.setUniform1f("lightRadius", 10.0f);

    ofPushMatrix();
    ofMultMatrix(getGlobalTransformMatrix());
    mesh.draw();
    ofPopMatrix();

    texture.unbind();
    shader.end();
}

void Terrain::generateMesh() {
    mesh.clear();
    mesh.setMode(OF_PRIMITIVE_TRIANGLES);

    // Concentric rings edgeLength apart. Each ring gets as many vertices as fit around its
    // circumference at edgeLength spacing, so triangle edges stay close to edgeLength.
    const int ringCount = std::max(1, static_cast<int>(std::round(radius / edgeLength)));

    auto addVertex = [this](float x, float z) {
        const float dist = std::sqrt(x * x + z * z);
        const float y = dist < flatRadius ? 0.0f : ofRandom(minHeight, maxHeight);
        mesh.addVertex(glm::vec3(x, y, z));
        mesh.addTexCoord(glm::vec2(x, z) / tileSize); // One texture repeat every tileSize units
    };

    // Ring 0: the centre
    addVertex(0.0f, 0.0f);
    ofIndexType prevStart = 0;
    int prevCount = 1;

    for (int ring = 1; ring <= ringCount; ++ring) {
        const float r = ring * edgeLength;
        const int count = std::max(6, static_cast<int>(std::round(TWO_PI * r / edgeLength)));
        const ofIndexType start = mesh.getNumVertices();

        for (int k = 0; k < count; ++k) {
            const float theta = TWO_PI * k / count;
            addVertex(r * std::cos(theta), r * std::sin(theta));
        }

        stitchRings(prevStart, prevCount, start, count);
        prevStart = start;
        prevCount = count;
    }

    computeNormals();
}

void Terrain::addTriangle(ofIndexType a, ofIndexType b, ofIndexType c) {
    const glm::vec3& pa = mesh.getVertex(a);
    const glm::vec3& pb = mesh.getVertex(b);
    const glm::vec3& pc = mesh.getVertex(c);

    // Flip the winding if this order would face down
    if (glm::cross(pb - pa, pc - pa).y < 0.0f) std::swap(b, c);

    mesh.addIndex(a);
    mesh.addIndex(b);
    mesh.addIndex(c);
}

void Terrain::stitchRings(ofIndexType innerStart, int innerCount, ofIndexType outerStart, int outerCount) {
    // Centre point: a fan to the first ring
    if (innerCount == 1) {
        for (int j = 0; j < outerCount; ++j) {
            addTriangle(innerStart, outerStart + j, outerStart + (j + 1) % outerCount);
        }
        return;
    }

    auto inner = [&](int k) -> ofIndexType { return innerStart + k % innerCount; };
    auto outer = [&](int k) -> ofIndexType { return outerStart + k % outerCount; };

    // Walk both rings around the circle together. At each step, advance whichever ring gives the
    // shorter new edge, which keeps triangles close to equilateral. Each step adds one triangle,
    // so the band gets innerCount + outerCount of them.
    int i = 0, j = 0;
    while (i < innerCount || j < outerCount) {
        bool advanceInner;
        if (j >= outerCount) advanceInner = true;
        else if (i >= innerCount) advanceInner = false;
        else {
            const float innerEdge = glm::distance2(mesh.getVertex(inner(i + 1)), mesh.getVertex(outer(j)));
            const float outerEdge = glm::distance2(mesh.getVertex(inner(i)), mesh.getVertex(outer(j + 1)));
            advanceInner = innerEdge < outerEdge;
        }

        if (advanceInner) {
            addTriangle(inner(i), inner(i + 1), outer(j));
            ++i;
        } else {
            addTriangle(inner(i), outer(j), outer(j + 1));
            ++j;
        }
    }
}

void Terrain::computeNormals() {
    std::vector<glm::vec3> normals(mesh.getNumVertices(), glm::vec3(0.0f));
    const auto& indices = mesh.getIndices();
    const auto& vertices = mesh.getVertices();

    // Area-weighted face normals, summed per vertex
    for (size_t t = 0; t + 2 < indices.size(); t += 3) {
        const ofIndexType a = indices[t], b = indices[t + 1], c = indices[t + 2];
        const glm::vec3 n = glm::cross(vertices[b] - vertices[a], vertices[c] - vertices[a]);
        normals[a] += n;
        normals[b] += n;
        normals[c] += n;
    }

    for (auto& n : normals) n = glm::length2(n) > 0.0f ? glm::normalize(n) : glm::vec3(0, 1, 0);
    mesh.addNormals(normals);
}
