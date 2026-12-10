#include "Player/player.h"
#include "ofVectorMath.h"
#include "utils/gameClock.h"

Player::Player() : armAndHand() {
	setNearClip(0.1f);
	setFarClip(10000.0f);
	position = glm::vec3(0, 2, 0); // Set to origin, with default height
	orientation = glm::quat(1, 0, 0, 0); // nothing

	BASE_SIDE = glm::vec3(1, 0, 0);
	BASE_UP = glm::vec3(0, 1, 0);
	BASE_FORWARD = glm::vec3(0, 0, 1); // don't need to store all three, note

	// Foot Steps
	if(!footstepSounds[0].load("Sound/Player/RightFoot.mp3")) {
		ofLogError("Player") << "Failed to load right footstep sound";
	} else {
		ofLogVerbose("Player") << "Right footstep sound loaded successfully";
	}
	if(!footstepSounds[1].load("Sound/Player/LeftFoot.mp3")) {
		ofLogError("Player") << "Failed to load left footstep sound";
	} else {
		ofLogVerbose("Player") << "Left footstep sound loaded successfully";
	}

	// Shader
	if(!lightShader.load("shaders/Player/light")) {
        ofLogError("Player") << "Failed to load light shader";
    } else {
        ofLogNotice("Player") << "Light Shader loaded";
    }
	
	armAndHand.setParent(*this);
	armAndHand.setShader(lightShader);
	armAndHand.setup();
}

void Player::update(float deltaTime) {
	if(closestAction > actionRange) {
		action = nullptr;
		closestAction = std::numeric_limits<float>::max();
	}
	glm::vec3 move(0.0f);

	// WASD movement
	if (ofGetKeyPressed('w')) move += getqForward();
	if (ofGetKeyPressed('s')) move -= getqForward();
	if (ofGetKeyPressed('a')) move -= getqSide();
	if (ofGetKeyPressed('d')) move += getqSide();

	move.y = 0.0f; // Lock y movement

	if (glm::length(move) > 0.0f) {
		move = glm::normalize(move) * (speed / debuff) * (!freeze) * deltaTime;

		const glm::vec3 target = position + move;
		if (!isColliding(target)) {
			position = target;
		} else {
			const glm::vec3 moveX(move.x, 0.0f, 0.0f);
			if (moveX.x != 0.0f && !isColliding(position + moveX)) {
				position += moveX;
			}

			const glm::vec3 moveZ(0.0f, 0.0f, move.z);
			if (moveZ.z != 0.0f && !isColliding(position + moveZ)) {
				position += moveZ;
			}
		}

		// Footstep sounds
		if(GameClock::time - footStepTimer >= stepCooldown && glm::distance2(getPosition(), position) > pow(speed * deltaTime, 2) * 0.1f) { // Play footstep sound every 0.5 seconds
			footStepTimer = GameClock::time;
			// lastFoot = !lastFoot; // Alternate between left and right foot
			footstepSounds[!lastFoot].play(); // NOTE: I don't like the other sound atm. So only using the left foot one
		}
	}
	setPosition(position);
	setOrientation(orientation);

	armAndHand.update(deltaTime);
}

void Player::draw(const ofShader* shader) const {
	if(shader) {
		armAndHand.draw(shader);
		return;
	}

	lightShader.begin();
	lightShader.setUniform1f("t", GameClock::time);
	lightShader.setUniform3f("lightColor", lightColor);
	lightShader.setUniform3f("lightPos", getFire().getGlobalPosition());
	lightShader.setUniform3f("viewPos", getGlobalPosition());

	armAndHand.draw();

	lightShader.end();

	armAndHand.getFire().draw();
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

void Player::reset() {
	resetPose(glm::vec3(0, 2, 0));
	position = glm::vec3(0, 2, 0); // Set to origin, with default height
	orientation = glm::quat(1, 0, 0, 0); // nothing

	BASE_SIDE = glm::vec3(1, 0, 0);
	BASE_UP = glm::vec3(0, 1, 0);
	BASE_FORWARD = glm::vec3(0, 0, 1); // don't need to store all three, note

	// Shader
	if(!lightShader.load("shaders/Player/light")) {
        ofLogError("Player") << "Failed to load light shader";
    } else {
        ofLogNotice("Player") << "Light Shader loaded";
    }
	
	armAndHand.setParent(*this);
	armAndHand.setShader(lightShader);
	armAndHand.setup();

	endTimes = false;
	debuff = 1.0f;
}

void Player::setAction(ActionItem* _action, glm::vec3 pos) {
	auto dist = glm::distance2(getPosition(), pos);

	if(dist < closestAction && dist <= actionRange) {
		action = _action;
		closestAction = dist;
	}
}