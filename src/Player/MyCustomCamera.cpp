#include "Player/MyCustomCamera.h"

MyCustomCamera::MyCustomCamera() {
	pitchAngle = 0.0f;
	yawAngle = 0.0f;
    position = glm::vec3(0, 0, 0);
    orientation = glm::quat(1, 0, 0, 0); // nothing

    BASE_SIDE = glm::vec3(1, 0, 0);
    BASE_UP = glm::vec3(0, 1, 0);
    BASE_FORWARD = glm::vec3(0, 0, 1); // don't need to store all three, note

	setNearClip(0.1f);
	setFarClip(20000.0f);
}

void MyCustomCamera::update(float deltaTime) {
}

//X (About current side vector)
void MyCustomCamera::pitch(float amt) {
    pitchAngle = glm::clamp(
        pitchAngle + amt,
        -MAX_PITCH_DIFF,
        MAX_PITCH_DIFF
    );

    updateOrientation();
}

void MyCustomCamera::yaw(float amt) {
    yawAngle += amt;
    updateOrientation();
}

// forward = Ry(yaw) * Rx(pitch) * (0, 0, -1) = (-cos p * sin y, sin p, -cos p * cos y), inverted here
void MyCustomCamera::lookAlong(const glm::vec3& dir) {
    if (glm::length2(dir) < 1e-8f) return;
    glm::vec3 d = glm::normalize(dir);

    yawAngle = std::atan2(-d.x, -d.z);
    pitchAngle = glm::clamp(std::asin(glm::clamp(d.y, -1.0f, 1.0f)), -MAX_PITCH_DIFF, MAX_PITCH_DIFF);

    updateOrientation();
}

void MyCustomCamera::resetPose(const glm::vec3& pos) {
    resetTransform();
    pitchAngle = 0.0f;
    yawAngle = 0.0f;
    position = pos;
    setPosition(position);
    updateOrientation();
}

void MyCustomCamera::updateOrientation() {
    glm::quat yawRotation =
        glm::angleAxis(yawAngle, BASE_UP);

    glm::quat pitchRotation =
        glm::angleAxis(pitchAngle, BASE_SIDE);

    orientation =
        glm::normalize(yawRotation * pitchRotation);

    setOrientation(orientation);
}

glm::vec3 MyCustomCamera::getqForward() const {
    return ((orientation * -BASE_FORWARD)); // because we look down -z axis
}


glm::vec3 MyCustomCamera::getqSide() const {
	return orientation * BASE_SIDE;
}


glm::vec3 MyCustomCamera::getqUp() const {
	return orientation * BASE_UP;
}
