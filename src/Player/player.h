#pragma once

#include "Player/MyCustomCamera.h"
#include "Player/ArmAndHand.h"
#include "utils/gameSound.h"
#include "utils/gameClock.h"
#include "utils/ofLogModule.h"
#include "Items/actionItem.h"

class Player : public MyCustomCamera, private ofLogModule {
public:
	Player();
	~Player() = default;
	
	void update(float deltaTime);
	void draw(const ofShader* shader = nullptr) const;

	void mouseMoved(int x, int y);
	void resetMouse();

	void setAction(ActionItem*, glm::vec3 pos);
	inline void setIsColliding(std::function<bool (const glm::vec3&)> _isColliding) { isColliding = _isColliding; }

	inline float getClosestAction() const { return closestAction; }

	inline void setClosestAction(float dist) { closestAction = dist; }

	ActionItem* action = nullptr;
	inline float getActionRange() const { return actionRange; }

	// Callbacks (mainly to get around const reference limitation)
	inline void setFreeze(bool _freeze) { freeze = _freeze; }
	inline void movePlayer(glm::vec3& _position) { setPosition(_position); position = _position; }

	inline void itsJover() { endTimes = true; }
	inline void setDebuff(float val) { debuff = ofClamp(val, 1, 100); }

	inline const FireParticleSystem& getFire() const { return armAndHand.getFire(); }

	void reset();
private:
	const float rotationSpeed = 1.0f, speed = 10.0f, actionRange = 10.0f;

	float mouseSensitivity = 0.003f;
	glm::vec2 lastMousePosition{0.0f};
	bool mouseInitialized = false;

	ArmAndHand armAndHand;

	const float lightRadius = 35.0f;
	const ofColor lightColor = ofColor::lightGoldenRodYellow;

	// NOTE: Maybe player should retain it's own shader, and rooms should have their own shader.
	// NOTE: Maybe this should be a reference to the room the player is currently in's shader
	ofShader lightShader;

	float closestAction = std::numeric_limits<float>::max();

	// Foot Steps
	GameSound footstepSounds[2];
	float footStepTimer = 0.0f, stepCooldown = 0.5f; // Timer to track time since last footstep sound
	bool lastFoot = false;

	// Room Flags
	// British
	bool freeze = false;

	// Final
	bool endTimes = false;
	float debuff = 1.0f;

	// Outside functions
	std::function<bool (const glm::vec3&)> isColliding;
};
