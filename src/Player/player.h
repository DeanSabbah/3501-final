#pragma once

#include <functional>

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
	inline void setAction(std::function<void ()> _action) { action = _action; }
	inline void setIsColliding(std::function<bool (const glm::vec3&)> _isColliding) { isColliding = _isColliding; }

	inline float getClosestDoorDistance() const { return closestDoorDistance; }
	inline bool getDoorState() const { return doorState; }

	inline void setClosestDoorDistance(float dist) { closestDoorDistance = dist; }
	inline void setDoorState(bool state) { doorState = state; }

	inline float getActionRange() const { return actionRange; }
	inline std::function<void ()> getAction() { return action; }

	inline const glm::mat4& getLanternTransform() const { return armAndHand.getLanternTransform(); }
	inline const FireParticleSystem& getFire() const { return armAndHand.getFire(); }
private:
	const float rotationSpeed = 1.0f, speed = 10.0f, actionRange = 15.0f;

	float mouseSensitivity = 0.003f;
	glm::vec2 lastMousePosition{0.0f};
	bool mouseInitialized = false;

	ArmAndHand armAndHand;

	// TODO: Move this to rooms
	ofShader* lightShader = nullptr;

	// Outside functions
	std::function<bool (const glm::vec3&)> isColliding;
	std::function<void ()> action = nullptr;

	float closestDoorDistance = std::numeric_limits<float>::max();
	bool doorState; // Door state: true = open, false = closed
};
