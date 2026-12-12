#pragma once

#include <ofMain.h>

#include "Building/door.h"
#include "Player/player.h"
#include "Particles/particleSystem.h"
#include "utils/gameClock.h"
#include "utils/globals.h"
#include "utils/gameSound.h"
#include "utils/gridHelper.h"
#include "utils/animatedModel.h"
#include "utils/ofGameNode.h"
#include "utils/ofLogModule.h"
#include "Items/ofModelNode.h"

const float DEFAULT_ROOM_HEIGHT = 4.0f; // All rooms will have the same height (except for the final room)
const float DEFAULT_ROOM_WIDTH = 10.0f; // Default width of a room
const float DEFAULT_ROOM_LENGTH = 10.0f; // Default length of a room

const float MIN_ROOM_DIMENSION = 5.0f; // Minimum width and length of a room. I'm not even checking this 😭

enum WallIndex {
    FRONT_WALL = 0,
    RIGHT_WALL = 1,
    BACK_WALL = 2,
    LEFT_WALL = 3
};

// Base Room class.
class Room : public ofGameNode {
public:
    Room(const Player& player, bool window, float width, float length, const glm::vec2& position);

    ~Room();

    virtual void setup();

    inline float getHeight() const { return height; }
    inline float getWidth() const { return width; }
    inline float getLength() const { return length; }
    Door* getMainDoor() const { return mainDoor; }
    std::vector<Door*> const getDoors() const { return doors; }

    virtual void draw() const override;
    virtual void update(float deltaTime) override;

    bool isInside(const ofNode& other) const;
    virtual inline bool getVisited() const { return visited; }

    glm::vec3 toLocal(const glm::vec3& world) const;
    inline glm::vec3 getCenter() const { return glm::vec3(width / 2.0f, 0.0f, length / 2.0f); }
    glm::vec3 getGlobalCenter() const;
    
    virtual bool isColliding(const glm::vec3& other, glm::vec3* normal = nullptr) const;
    inline bool isDoorOpen() const { return mainDoor && mainDoor->isOpen(); }

    // Callback binds
    static inline void bindTestAction(std::function<void(ActionItem*, const glm::vec3&)> func) { testAction = func; }
    static inline void bindSetShader(std::function<void (const ofShader&)> func) { setPlayerShader = func; }
    static inline void bindResetShader(std::function<void ()> func) { resetPlayerShader = func; }
    static inline void bindExtiguishFire(std::function<void (const glm::vec3&)> func) { extinguishFire = func; }
    static inline void bindLightFire(std::function<void ()> func) { lightFire = func; }
    static inline void bindSseShader(std::function<void (const ofShader*, std::function<void()>)> func) { setSseShader = func; }
    protected:
    // Room properties
    const glm::vec2 position;// position of the bottom left corner of the room, always at y = 0
    float height = DEFAULT_ROOM_HEIGHT;
    const float width, length;
    const bool window;
    bool visited = false;

    vector<ofGameNode*> roomObjects;
    inline void addObject(ofGameNode* object) { roomObjects.push_back(object); }
    inline void removeObject(ofGameNode* object) {
        roomObjects.erase(std::remove(roomObjects.begin(), roomObjects.end(), object), roomObjects.end());
    }

    // Doors
    Door* mainDoor;
    std::vector<Door*> doors; // Only really exists for entryway
    
    // Mesh and texture stuff
    const float tileSize = 2.0f;
    const int resolution = 4;

    virtual void generateQuads();

    virtual void setLightUniforms() const;

    std::array<std::vector<Opening>, 4> wallOpenings;

    // Collision helpers for wall cuts (all take room-local points)
    float wallU(int wall, const glm::vec3& p) const;        // Distance along the wall, matching generateQuads
    float wallDistance(int wall, const glm::vec3& p) const; // Perpendicular distance from the wall's line
    bool isOpeningBlocked(int wall, const Opening& opening) const; // A closed door fills the cut
    bool isInOpening(int wall, const glm::vec3& p) const;   // p can pass through a cut in this wall

    ofTexture wallTexture, floorTexture, ceilingTexture;
    ofMesh floorMesh, ceilingMesh, wallMesh;

    // Shader
    ofShader lightShader;
    const ofColor lightColor = ofColor::lightGoldenRodYellow;

    // Audio Helper
    inline bool muffled() const { return !(isInside(player) || isDoorOpen()); }

    // Player reference
    const Player& player;

    // Static Callbacks
    static inline std::function<void (ActionItem*, const glm::vec3&)> testAction;
    static inline std::function<void (const ofShader&)> setPlayerShader;
    static inline std::function<void ()> resetPlayerShader;
    static inline std::function<void (const glm::vec3&)> extinguishFire;
    static inline std::function<void ()> lightFire;
    static inline std::function<void (const ofShader*, std::function<void()>)> setSseShader;
    private:
    LOG_MODULE("Room")
};

// Entryway class. Spawn room
class Entryway : public Room {
public:
    Entryway(const Player& player, float width, float length, const glm::vec2& position);
    Entryway(const Player& player, const glm::vec2& position);

    ~Entryway() = default;

    virtual void setup() override;
    
    virtual void draw() const override;

    virtual void generateQuads() override;

    virtual inline bool getVisited() const override { return false; }
private:
    LOG_MODULE_OVERRIDE("Entryway")
    Door* entryDoor;
};

// Main hallway. Connects all the rooms
class Hallway : public Room {
public:
    Hallway(const Player& player, float width, float length, const glm::vec2& position);
    Hallway(const Player& player, const glm::vec2& position);

    ~Hallway() = default;

    virtual void setup() override;

    virtual void draw() const override;

    virtual void generateQuads() override;

    virtual inline bool getVisited() const override { return false; }
private:
    LOG_MODULE_OVERRIDE("Hallway")
};

/* -------------------------- EVENT ROOMS -------------------------- */

// Base EventRoom class.
class EventRoom : public Room {
public:
    EventRoom(const Player& player, bool window, float width, float length, const glm::vec2& position);

    inline bool getTriggered() const { return eventTriggered; }
    inline bool getInprogress() const { return inProgress; }
    inline bool getComplete() const {return eventTriggered && !inProgress; }
protected:
    virtual void event() = 0;
    int eventState = 0;

    // States:
    // - Triggered and inProgress == False: Not triggered yet
    // - Triggered and inProgress == True: Event is currently happening
    // - Triggered == True and inProgress == False: Event has finished
    bool eventTriggered = false, inProgress = false;
    float eventLen, eventTime;
private:
    LOG_MODULE_OVERRIDE("EventRoom")
};

// TODO: Add state enums to all rooms
class GrandHall : public EventRoom {
public:
    GrandHall(const Player& player, float width, float length, const glm::vec2& position);
    GrandHall(const Player& player, const glm::vec2& position);

    ~GrandHall() { delete silhouette; }

    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;
    virtual void setLightUniforms() const override;
    void setSseUniforms();

    inline Silhouette* getSihlouette() { return silhouette; }

    inline ofShader& getSse() { return sse; }

    inline void bindJover(std::function<void()> _notifyJover) { notifyJover = _notifyJover; }
    inline void bindUpdateDebuff(std::function<void(float)> _updateDebuff) { updateDebuff =  _updateDebuff; }
    inline void bindSignalGameover(std::function<void()> _signal) { signalGameOver = _signal; }

private:
    LOG_MODULE_OVERRIDE("GrandHall")
    void event() override;

    Silhouette *silhouette;

    GameSound lightSwitch, whoosh, hum;

    // Lol, signal, update and notify 😆
    std::function<void()> notifyJover;
    std::function<void(float)> updateDebuff;
    std::function<void()> signalGameOver;

    ofShader sse;
};

class OldMan : public EventRoom {
public:
    OldMan(const Player& player, float width, float length, const glm::vec2& position);
    OldMan(const Player& player, const glm::vec2& position);

    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;

private:
    LOG_MODULE_OVERRIDE("OldMan")
    void event() override;

    float initialDistance; // For snoring

    GameSound snoring, pleading, yelling;

    mutable AnimatedModel guy;
    mutable ofModelNode bed;

    RainParticles rain;
};

class BritishRoom : public EventRoom {
public:
    BritishRoom(const Player& player, float width, float length, const glm::vec2& position);
    BritishRoom(const Player& player, const glm::vec2& position);

    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;
    virtual void setLightUniforms() const override;

    inline void bindPlayerFreeze(std::function<void (bool)> setFreeze) { setPlayerFreeze = setFreeze; }
    inline void bindPlayerMove(std::function<void (glm::vec3&)> setPosition) { movePlayer = setPosition; }
private:
    LOG_MODULE_OVERRIDE("BritishRoom")
    void event() override;

    float initialDistance; // For radio
    const float speed = 5.0f; // For guy
    bool move = false;
    bool setShader = false;

    GameSound music, mind, wanker;

    mutable ofModelNode guy, table, radio, light;

    ofPlanePrimitive jackPlane;
    ofTexture jack;

    const glm::vec3 targetPos = getCenter() + glm::vec3(0, 0, -2.5);
    const glm::vec3 playerTarget = getCenter() + glm::vec3(0, 2, -6.5);

    RainParticles rain;

    // To get around player being a const reference
    std::function<void(bool)> setPlayerFreeze;
    std::function<void(glm::vec3&)> movePlayer;
};

class LightningRoom : public EventRoom {
public:
    LightningRoom(const Player& player, float width, float length, const glm::vec2& position);
    LightningRoom(const Player& player, const glm::vec2& position);

    ~LightningRoom();

    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;

    inline const ofShader& getStrechShader() const { return stretchSse; }
    inline const ofShader& getLightningShader() const { return lightningSse; }

    inline bool isStretching() const { return stretchBlend > 0.0f; } // Stays true while the effect eases out
    glm::vec3 getWindowGlobalPosition() const;
    void setStretchUniforms() const;

    inline void lightningStrike(const float time) { lightningTimer = time; strikeCount++; thunder.play(); }

    inline void bindPlayerNudge(std::function<void (const glm::vec3& direction)> func) { nudgePlayer = func; }
    inline void bindUpdateDebuff(std::function<void(float)> _updateDebuff) { updateDebuff =  _updateDebuff; }
private:
    enum States {
        INITIAL = 0,
        STRETCH = 1,
        LIGHTNING = 2,
        COMPLETE = 3
    };
    LOG_MODULE_OVERRIDE("LightningRoom")
    void event() override;

    std::function<void (const glm::vec3& direction)> nudgePlayer;
    std::function<void(float)> updateDebuff;

    // Event values
    const float debuff = 25.0f, nudgeStrength = 7.5f, stretchStrength = 5.0f;
    const float modelSpacing = 2.5f, modelMoveMultiplier = 5.0f;
    float moveDiff = 0;
    float stretchBlend = 0.0f; // 0.1, eased in/out over time so the stretch never snaps
    const float stretchInTime = 0.2f, stretchOutTime = 0.2f; // Seconds

    const int strikes = 2; // There will be 2 strikes
    int strikeCount = 0;
    const float lightningLength = 1.2f;
    const float lightningFade = 0.3f; // Last part of a strike, where the white fades back to normal
    float lightningTimer = std::numeric_limits<float>::lowest(); // Long ago, so no strike is in progress at the start

    // TODO: Add more models
    // I'll add new models (probably), but I'll also reuse a bunch lol
    ofModelNode tableSet, radioCabinet, tub, toilet, bed;

    ofShader stretchSse;
    ofShader lightningSse;

    ofSoundPlayer thunder;

    Silhouette* silhouette;

    RainParticles rain;
};

// Not really an event room, but it will have 2 states
class CryingRoom : public Room {
public:
    CryingRoom(const Player& player, float width, float length, const glm::vec2& position);
    CryingRoom(const Player& player, const glm::vec2& position);
    
    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;
private:
    LOG_MODULE_OVERRIDE("CryingRoom")

    float initialDistance;

    // Bathroom themed
    ofModelNode guy, deadTub, sink, toilet;

    GameSound crying;

    RainParticles rain;
};

// Test room. Unused in release.
class TestRoom : public EventRoom {
public:
    TestRoom(const Player& _player, bool window, float _width, float _length, const glm::vec2& _position);
    TestRoom(const Player& _player, float _width, float _length, const glm::vec2& _position);
    TestRoom(const Player& _player, bool window, const glm::vec2& _position);
    TestRoom(const Player& _player, const glm::vec2& _position);

    ~TestRoom() = default;

    virtual void setup() override;

    virtual void update(float deltaTime) override;
    virtual void draw() const override;
private:
    LOG_MODULE_OVERRIDE("TestRoom")
    void event() override;
    ofModelNode testModel;
};
