#pragma once

#include <ofMain.h>

#include "Building/door.h"
#include "Player/player.h"
#include "Particles/particleSystem.h"
#include "utils/gridHelper.h"

const float DEFAULT_ROOM_HEIGHT = 4.0f; // All rooms will have the same height (except for the final room)
const float DEFAULT_ROOM_WIDTH = 10.0f; // Default width of a room
const float DEFAULT_ROOM_LENGTH = 10.0f; // Default length of a room

const float MIN_ROOM_DIMENSION = 5.0f; // Minimum width and length of a room

enum WallIndex {
    FRONT_WALL = 0,
    RIGHT_WALL = 1,
    BACK_WALL = 2,
    LEFT_WALL = 3
};

// Base Room class.
class Room : public ofNode{
    public:
        Room(const Player& _player, bool window, float _width, float _length, glm::vec2 _position);

        ~Room();

        virtual void setup();

        inline float getHeight() const { return height; }
        inline float getWidth() const { return width; }
        inline float getLength() const { return length; }
        Door* getMainDoor() const { return mainDoor; }
        std::vector<Door*> const getDoors() const { return doors; }

        virtual void draw() const override;
        virtual void update(float deltaTime);

        bool isInside(const ofNode& other) const;
        
        virtual bool isColliding(const glm::vec3& other, glm::vec3* normal = nullptr) const;
        inline bool isDoorOpen() const { return mainDoor->isOpen(); }
    protected:
        Door* mainDoor;
        std::vector<Door*> doors;
        const float height = DEFAULT_ROOM_HEIGHT, width, length;
        const glm::vec2 position; // position of the bottom left corner of the room, always at y = 0
        const bool window;
        float tileSize = 2.0f;

        const int resolution = 10;

        virtual void generateQuads(bool window);

        ofTexture wallTexture, floorTexture, ceilingTexture;
        ofMesh floorMesh, ceilingMesh, wallMesh;

        ofShader lightShader; // TODO: Make light shader for each room, then remove global one

        const Player& player;
};

// Entryway class. Spawn room
class Entryway : public Room {
    public:
        Entryway(const Player& _player, float _width, float _length, glm::vec2 _position);
        Entryway(const Player& _player, glm::vec2 _position);

        ~Entryway() = default;

        virtual void setup() override;

        virtual void generateQuads(bool window) override;

        virtual void draw() const override;
        virtual void update(float deltaTime) override;
    private:
        Door* entryDoor;
};

/* -------------------------- EVENT ROOMS -------------------------- */

// Base EventRoom class.
class EventRoom : public Room {
    public:
        EventRoom(const Player& _player, bool window, float _width, float _length, glm::vec2 _position) : Room(_player, window, _width, _length, _position) {}
    protected:
        virtual void event() = 0;

        // States:
        // - Triggered and inProgress == False: Not triggered yet
        // - Triggered and inProgress == True: Event is currently happening
        // - Triggered == True and inProgress == False: Event has finished
        bool eventTriggered = false, inProgress = false;
        float eventLen, eventTime;
};

// Test room. Unused in release.
class TestRoom : public EventRoom {
    public:
        TestRoom(const Player& _player, bool window, float _width, float _length, glm::vec2 _position);
        TestRoom(const Player& _player, float _width, float _length, glm::vec2 _position);
        TestRoom(const Player& _player, bool window, glm::vec2 _position);
        TestRoom(const Player& _player, glm::vec2 _position);

        ~TestRoom() = default;

        virtual void setup() override;

        virtual void draw() const override;
        virtual void update(float deltaTime) override;
    private:
        void event() override;
};

class FinalRoom : public EventRoom {
    public:
        FinalRoom(const Player& _player, float _width, float _length, glm::vec2 _position);

        virtual void setup() override;

        virtual void draw() const override;
        virtual void update(float deltaTime) override;
    private:
        void event() override;

        Silhouette silhouette;
};
