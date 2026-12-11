#pragma once

#include <ofMain.h>

#include "utils/gameClock.h"
#include "utils/gameSound.h"
#include "utils/ofGameNode.h"
#include "utils/ofLogModule.h"
#include "Items/actionItem.h"

const float MIN_DOOR_WIDTH = 2.0f, DEFAULT_DOOR_WIDTH = 2.0f;
const float MIN_DOOR_HEIGHT = 3.0f, DEFAULT_DOOR_HEIGHT = 3.0f;

class Door : public ofGameNode, public ActionItem {
    public:
        Door(float _height, float _width) : height(_height), width(_width){}
        
        virtual void setup() {
            LOG_NOTICE << "Setting up door at position: " << getPosition().x << ", " << getPosition().y << ", " << getPosition().z;

            if(!doorTexture.load("textures/Rooms/door_tex.jpeg")) {
                LOG_ERROR << "Failed to load door texture";
            } else {
                LOG_VERBOSE << "Door texture loaded successfully";
            }

            if(!doorOpenSound.load("Sound/Door/freesound_community-doorlatch-83073.mp3")) {
                LOG_ERROR << "Failed to load door open sound";
            } else {
                LOG_VERBOSE << "Door open sound loaded successfully";
                doorOpenSound.setSpeed(2.0f);
            }
            if(!doorCloseSound.load("Sound/Door/dragon-studio-door-close-effect-382710.mp3")) {
                LOG_ERROR << "Failed to load door close sound";
            } else {
                LOG_VERBOSE << "Door close sound loaded successfully";
                doorCloseSound.setVolume(0.75f);
            }
            if(!doorSwingSound.load("Sound/Door/universfield-creaking-door-03-487855.mp3")) {
                LOG_ERROR << "Failed to load door swing sound";
            } else {
                LOG_VERBOSE << "Door swing sound loaded successfully";
                doorSwingSound.setVolume(0.6f);
                doorSwingSound.setSpeed(doorSwingSound.getDuration() / swingSpeed);
            }
            if(!doorLockedSound.load("Sound/Door/freesound_community-trying-to-open-a-locked-door-trimmed.mp3")) {
                LOG_ERROR << "Failed to load door locked sound";
            } else {
                LOG_VERBOSE << "Door locked sound loaded successfully";
                doorLockedSound.setVolume(0.3f);
            }
            if(!lockSound.load("Sound/Door/audiopapkin-turning-key-in-the-door-lock-trimmed.mp3")) {
                LOG_ERROR << "Failed to load lock sound";
            } else {
                LOG_VERBOSE << "Lock sound loaded successfully";
                doorLockedSound.setVolume(0.2f);
            }

            actionString = "open door";
            action = [this]() -> void { toggleOpen(); };

            LOG_VERBOSE << "Door setup complete";
        }

        virtual void draw() const override = 0;

        inline bool isOpen() const { return open; }
        inline bool isLocked() const { return locked; }
        virtual inline float getHeight() const { return height; }
        virtual inline float getWidth() const { return width; }

        glm::vec3 getActionPosition() const override {
            const glm::mat4 parentM = getParent() ? getParent()->getGlobalTransformMatrix() : glm::mat4(1.0f);
            return parentM * glm::vec4(getPosition() + glm::vec3(width / 2.0f, 0.0f, 0.0f), 1.0f);
        }

        // NOTE: Maybe doors should be closable even when locked (like school doors)
        void setOpen(bool _open) {
            if(!locked && open != _open) {
                open = _open;
                if(doorSwingSound.isPlaying()) {
                    float lastSwing = ofClamp(GameClock::time - swingTimer, 0.001, doorSwingSound.getDuration());
                    doorSwingSound.setPosition(1 -  lastSwing/doorSwingSound.getDuration());
                    if(open) {
                        soundQueue.pop_back();
                    } else soundQueue.push_back(&doorCloseSound);
                } else {
                    soundQueue.push_back(&doorSwingSound);
                    if(_open) {
                    soundQueue.push_front(&doorOpenSound);
                    } else {
                        soundQueue.push_back(&doorCloseSound);
                    }
                }
                swingTimer = GameClock::time;
            } else if(locked) {
                if(GameClock::time - lastLockAttemptTime >= lockCooldown) {
                    soundQueue.push_back(&doorLockedSound);
                    lastLockAttemptTime = GameClock::time;
                }
            }
            actionString = open? "close door" : "open door";
        }
        inline void toggleOpen() { setOpen(!open); }
        
        inline void lock() {
            if(locked) return;
            soundQueue.push_back(&lockSound);
            locked = true;
        }
        inline void unlock() {
            if(!locked) return;
            locked = false;
            soundQueue.push_back(&lockSound);
        }

        virtual bool isColliding(const glm::vec3& other) const = 0; 
    protected:
        // Characteristics
        bool open = false, locked = false;
        const float height = DEFAULT_DOOR_HEIGHT, width = DEFAULT_DOOR_WIDTH;
        const float swingSpeed = 1.0f; // Time it takes to swing the door open or closed in seconds
        float currentAngle = 0.0f; // Current angle of the door

        ofImage doorTexture;

        // Helper functions
        virtual void generateDoorMesh() = 0;

        // Sound
        std::deque<ofSoundPlayer*> soundQueue;
        ofSoundPlayer* lastPlayed = nullptr;
        GameSound doorOpenSound, doorCloseSound, doorSwingSound, doorLockedSound, lockSound;
        float swingTimer = std::numeric_limits<float>::max(); // Stores when the door was last swung
        float lastLockAttemptTime = 0.0f; // Stores when the door was last attempted to be opened while locked
        const float lockCooldown = 0.3f; // Cooldown time for lock sound
    private:
        LOG_MODULE("Door");
};

class SingleDoor : public Door {
    public:
        SingleDoor(float _height, float _width);
        SingleDoor();

        ~SingleDoor() = default;

        virtual void draw() const override;
        virtual void update(float deltaTime) override;

        virtual bool isColliding(const glm::vec3& other) const override; 
    private:
        LOG_MODULE_OVERRIDE("SingleDoor");
        // Visuals
        ofMesh doorMesh;

        // Helper functions
        virtual void generateDoorMesh() override;
};

class DoubleDoor : public Door {
    public:
        DoubleDoor(float _height, float _width);
        DoubleDoor();

        ~DoubleDoor() = default;

        void draw() const override;
        virtual void update(float deltaTime) override;

        virtual bool isColliding(const glm::vec3& other) const override;
    private:
        LOG_MODULE_OVERRIDE("DoubleDoor");
        // Visuals
        ofMesh leafMesh;

        // Helper functions
        void generateDoorMesh() override;

        glm::mat4 leafTransform(bool right) const;
};