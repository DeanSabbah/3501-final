#pragma once

#include <ofxAssimpModelLoader.h>
#include "utils/ofGameNode.h"

class ofModelNode : public ofxAssimpModelLoader, public ofGameNode {
    public:
        void update(float deltaTime) override;
        void draw() const override;

        // Position
        using ofNode::setPosition;
        using ofNode::getPosition;

        // Scale
        using ofNode::setScale;
        using ofNode::getScale;
};