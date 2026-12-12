#pragma once

#include <ofMain.h>

#include "utils/ofGameNode.h"
#include "utils/gameClock.h"
#include "utils/ofLogModule.h"
#include "Player/player.h"

// Circular terrain made of roughly equilateral triangles (edges ~edgeLength long).
// Vertices get a random height in [minHeight, maxHeight], except those within flatRadius
// of the centre, which stay level with the ground (y = 0).
class Terrain : public ofGameNode {
    public:
        Terrain(const Player& player, float _radius = 100.0f, float _minHeight = -0.5f, float _maxHeight = 1.0f,
                float _flatRadius = 32.5f, float _edgeLength = 3.0f);

        void setup();

        void update(float deltaTime) override;
        void draw() const override;

        inline float getRadius() const { return radius; }
        inline const ofMesh& getMesh() const { return mesh; }
    private:
        LOG_MODULE("Terrain")
        const float radius, minHeight, maxHeight, flatRadius, edgeLength;
        const float tileSize = 3.0f; // World units covered by one repeat of the texture

        const int numTrees = 500;

        ofMesh mesh;

        ofShader shader;
        ofTexture texture;

        ofModelNode tree, tree2;
        vector<ofModelNode*> trees = {&tree, &tree2};
        vector<glm::mat4> treeTransforms; // Local to the terrain

        void generateMesh();
        void placeTrees();

        // Adds a triangle wound counter-clockwise when seen from above, so its normal points up
        void addTriangle(ofIndexType a, ofIndexType b, ofIndexType c);
        // Triangulates the band between two concentric rings whose first vertices sit at angle 0
        void stitchRings(ofIndexType innerStart, int innerCount, ofIndexType outerStart, int outerCount);
        void computeNormals();

        const Player& player;
};
