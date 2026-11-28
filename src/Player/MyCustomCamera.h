#pragma once

#include "ofCamera.h"
#include <ofMain.h>

const float MAX_PITCH_DIFF = glm::radians(45.0f);

class MyCustomCamera : public ofCamera {
public:
    MyCustomCamera();

    void update(float deltaTime);

    glm::vec3 getqForward() const;
    glm::vec3 getqSide() const; 
    glm::vec3 getqUp() const;

    void pitch(float a);
    void roll(float a);
    void yaw(float a);
    
    inline glm::quat getOrientation() const { return orientation; }
protected:
    glm::vec3 position;
    glm::quat orientation;

    glm::vec3 BASE_UP;
    glm::vec3 BASE_SIDE;
    glm::vec3 BASE_FORWARD;
private:
    float pitchAngle = 0.0f;
    float yawAngle = 0.0f;

    void updateOrientation();
};
