#include "Player/player.h"

Player::Player() : armAndHand(*this) {
	setNearClip(0.1f);
	setFarClip(10000.0f);
	position = glm::vec3(0, 2, 0); // Set to origin, with default height
	orientation = glm::quat(1, 0, 0, 0); // nothing

	BASE_SIDE = glm::vec3(1, 0, 0);
	BASE_UP = glm::vec3(0, 1, 0);
	BASE_FORWARD = glm::vec3(0, 0, 1); // don't need to store all three, note
}

void Player::update(float deltaTime) {
	if(closestDoorDistance > actionRange) {
		action = nullptr;
		closestDoorDistance = std::numeric_limits<float>::max();
	}
	glm::vec3 move(0.0f);

	// WASD movement
	if (ofGetKeyPressed('w')) move += getqForward();
	if (ofGetKeyPressed('s')) move -= getqForward();
	if (ofGetKeyPressed('a')) move -= getqSide();
	if (ofGetKeyPressed('d')) move += getqSide();

	move.y = 0.0f;

	if (glm::length(move) > 0.0f) {
		move = glm::normalize(move) * speed * deltaTime;
		if(!isColliding(position + move)) position = position + move;
	}
	setPosition(position);
	setOrientation(orientation);

	armAndHand.update(deltaTime);
}

void Player::draw() const {
	armAndHand.draw();
}

void Player::mouseMoved(int x, int y) {
	if(!mouseInitialized) {
		lastMousePosition = glm::vec2(x, y);
		mouseInitialized = true;
		return;
	}

	float dx = static_cast<float>(x) - lastMousePosition.x;
	float dy = static_cast<float>(y) - lastMousePosition.y;
	lastMousePosition = glm::vec2(x, y);

	yaw(-dx * mouseSensitivity);
	pitch(-dy * mouseSensitivity);
}

void Player::resetMouse() {
	mouseInitialized = false;
}

void Player::setShader(ofShader& shader) {
	lightShader = &shader;
	armAndHand.setShader(&shader);
}