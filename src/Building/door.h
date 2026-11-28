#pragma once

#include <ofMain.h>

const float MIN_DOOR_WIDTH = 8.0f, DEFAULT_DOOR_WIDTH = 8.0f;

class Door : public ofMesh {
    public:
        Door(float _height, float _width, glm::vec3 _position, ofTexture _doorTexture) : height(_height), width(_width), position(_position), doorTexture(_doorTexture) {}
        
        void draw();

        void open();
        void close();
        void lock();
        void unlock();
    private:
        // Characteristics
        bool isOpen = false, locked = false;
        float height, width = DEFAULT_DOOR_WIDTH;
        glm::vec2 position; // position of the bottom left corner of the door, height is always at y = 0

        // Visuals
        ofMesh doorMesh;
        ofTexture doorTexture;

        // Helper functions
        void generateDoorMesh();
};