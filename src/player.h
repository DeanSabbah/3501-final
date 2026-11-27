#pragma once

#include <ofxAssimpModelLoader.h>

#include "MyCustomCamera.h"
#include "ArmAndHand.h"

class Player : public MyCustomCamera {
public:
	Player();
	~Player();
	
	void update(float deltaTime);
	void customDraw();

	void mouseMoved(int x, int y);
	void resetMouse();
private:
	const float rotationSpeed = 1.0f, speed = 10.0f;

	float mouseSensitivity = 0.003f;
	glm::vec2 lastMousePosition{0.0f};
	bool mouseInitialized = false;

	ofxAssimpModelLoader lantern;
	ArmAndHand armAndHand;
};
