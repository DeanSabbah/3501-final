#pragma once

#include <ofMain.h>
#include "Building/door.h"

const float DEFAULT_ROOM_HEIGHT = 10.0f; // All rooms will have the same height
const float MIN_ROOM_DIMENSION = 10.0f; // Minimum width and length of a room
class Room {
    public:
        Room(float _width, float _length, glm::vec2 _position, ofTexture _wallTexture, ofTexture _floorTexture, ofTexture _ceilingTexture);

        virtual ~Room() = default;

        virtual void draw();
        virtual void update(float deltaTime) = 0;

        bool isInside(const ofNode& other) const;
    private:
        Door* mainDoor; //Each room will have at least one door
        const float height = DEFAULT_ROOM_HEIGHT, width, length;
        const glm::vec2 position; // position of the bottom left corner of the room, always at y = 0

        void generateQuads();

        ofTexture wallTexture, floorTexture, ceilingTexture;
        ofMesh floorMesh, ceilingMesh, wallMesh;
};

class EventRoom : public Room {
    public:
        EventRoom(float _width, float _length, glm::vec2 _position, ofTexture _wallTexture, ofTexture _floorTexture, ofTexture _ceilingTexture) : Room(_width, _length, _position, _wallTexture, _floorTexture, _ceilingTexture) {}

        virtual void draw() = 0;
        virtual void update(float deltaTime) = 0;
    private:
    protected:
        void event();
        bool eventTriggered = false;
};