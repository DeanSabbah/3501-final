#pragma once

#include "Player/MyCustomCamera.h"
#include "Player/ArmAndHand.h"

class Player : public MyCustomCamera {
public:
	Player();
	~Player() = default;
	
	void update(float deltaTime);
	void draw() const;

	void mouseMoved(int x, int y);
	void resetMouse();

	void setShader(ofShader&);

	inline const glm::mat4& getLanternTransform() const { return armAndHand.getLanternTransform(); }
	inline const FireParticleSystem& getFire() const { return armAndHand.getFire(); }
private:
	const float rotationSpeed = 1.0f, speed = 10.0f;

	float mouseSensitivity = 0.003f;
	glm::vec2 lastMousePosition{0.0f};
	bool mouseInitialized = false;

	ArmAndHand armAndHand;

	ofShader* lightShader = nullptr;
};
