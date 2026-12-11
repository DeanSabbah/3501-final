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

        // Bone look-at, layered on top of the current animation.
        // forward is the direction the character faces in model space.
        bool setLookBone(const std::string& boneName, const glm::vec3& forward = {0, 0, 1});
        void setLookTarget(const glm::vec3& globalTarget) { lookTarget = globalTarget; looking = true; }
        void clearLookTarget() { looking = false; }

    private:
        void applyLook();

        aiNode* lookBone = nullptr;
        glm::vec3 lookForward{0, 0, 1}, lookTarget{0};
        float lookWeight = 0.0f; // 0..1, eases the head in/out of tracking
        float lookSpeed = 3.0f;
        bool looking = false;
};
