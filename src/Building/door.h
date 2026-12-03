#pragma once

#include <ofMain.h>
#include <ofxAssimpModelLoader.h>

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
    private:
        // Characteristics
        bool open = false, locked = false;
        const float height = DEFAULT_DOOR_HEIGHT, width = DEFAULT_DOOR_WIDTH;
        const float swingSpeed = 105.0f; // Speed at which the door swings open/closed
        float currentAngle = 0.0f; // Current angle of the door
        // Visuals
        ofMesh doorMesh;
        ofImage doorTexture;

        // Helper functions
        virtual void generateDoorMesh();
};

class DoubleDoor : public Door {
    public:
        DoubleDoor(float _height, float _width, glm::vec3 _position, ofTexture _doorTexture);
        DoubleDoor();

        ~DoubleDoor() = default;

        void draw() const override;
        virtual void update(float deltaTime) override;
    private:
        // void generateDoorMesh() override;
};