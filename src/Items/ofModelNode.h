#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

class ofModelNode : public ofxAssimpModelLoader, public ofNode {
    public:
        void update(float deltaTime);
        void draw() const override;

        // Position
        using ofNode::setPosition;
        using ofNode::getPosition;

        // Scale
        using ofNode::setScale;
        using ofNode::getScale;
};