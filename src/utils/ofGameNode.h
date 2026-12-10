#pragma once

#include <ofMain.h>

class ofGameNode : public ofNode {
    public:
        virtual void update(float deltaTime) = 0;

        // Point used for action-range checks. Defaults to the node's origin.
        virtual glm::vec3 getActionPosition() const { return getGlobalPosition(); }
};