#pragma once

#include <ofMain.h>
#include <ofSoundPlayer.h>

const float MIN_DOOR_WIDTH = 2.0f, DEFAULT_DOOR_WIDTH = 2.0f;
const float MIN_DOOR_HEIGHT = 3.0f, DEFAULT_DOOR_HEIGHT = 3.0f;

class Door : public ofNode {
    public:
        Door(float _height, float _width);
        Door();

        ~Door() = default;

        virtual void setup();

        virtual void draw() const;
        virtual void update(float deltaTime);

        inline bool isOpen() const { return open; }
        inline bool isLocked() const { return locked; }
        inline float getHeight() const { return height; }
        inline float getWidth() const { return width; }

        void setOpen(bool open);
        
        inline void lock() { locked = true; }
        inline void unlock() { locked = false; }

        virtual bool isColliding(const glm::vec3& other) const; 
    private:
        // Characteristics
        bool open = false, locked = false;
        const float height = DEFAULT_DOOR_HEIGHT, width = DEFAULT_DOOR_WIDTH;
        const float swingSpeed = 1.0f; // Time it takes to swing the door open or closed in seconds
        float currentAngle = 0.0f; // Current angle of the door
        // Visuals
        ofMesh doorMesh;
        ofImage doorTexture;

        // Helper functions
        virtual void generateDoorMesh();

        // Sound
        ofSoundPlayer doorOpenSound, doorCloseSound, doorSwingSound, doorLockedSound;
        float swingTimer = std::numeric_limits<float>::max(); // Stores when the door was last swung
        float lastLockAttemptTime = 0.0f; // Stores when the door was last attempted to be opened while locked
        const float lockCooldown = 0.3f; // Cooldown time for lock sound
};

class DoubleDoor : public Door {
    public:
        DoubleDoor(float _height, float _width, glm::vec3 _position, ofTexture _doorTexture);
        DoubleDoor();

        ~DoubleDoor() = default;

        void draw() const override;
        virtual void update(float deltaTime) override;
    private:
        void generateDoorMesh() override;
};

class DummyDoor : public Door {
    public:
        DummyDoor(float _height, float _width, glm::vec3 _position, ofTexture _doorTexture);
        DummyDoor();

        ~DummyDoor() = default;

        void draw() const override;
    private:
        // void generateDoorMesh() override;
};