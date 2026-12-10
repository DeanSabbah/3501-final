#pragma once

#include <ofxGui.h>

#include "GUI/fullButton.h"
#include "Player/player.h"
#include "Building/room.h"
#include "Terrain/terrain.h"
#include "utils/gameSound.h"
#include "utils/ofLogModule.h"

class Level : protected ofLogModule {
public:
	Level(Player& _player, std::function<void(int)> _selectLevel, const string& levelName ) : ofLogModule(levelName), player(_player), selectLevel(_selectLevel) {
		fontSettings = ofTrueTypeFontSettings("Fonts/RubikDistressed-Regular.ttf", 16 * ofGetWidth()/1280); // Should scale with different resolutions
		
		if(font.load(fontSettings)) {
			LOG_NOTICE << "Font loaded";
		} else LOG_ERROR << "Loading font failed";
	}

	virtual ~Level() = default;

	virtual void setup() = 0;
	virtual void update(float deltaTime) = 0;
	virtual void draw() = 0;

	virtual void exit() = 0;

protected:
	float bounds = 1000.0f;

	Player& player;

	const std::function<void(int)> selectLevel;

	// The size is a placeholder; the constructor sets the real one.
	inline static ofTrueTypeFontSettings fontSettings{"Fonts/RubikDistressed-Regular.ttf", 16};
	ofTrueTypeFont font;
	ofColor fontColor = ofColor::white;
};

class MenuLevel : public Level {
public:
	MenuLevel(Player& _player, std::function<void(int)> _selectLevel, const string& levelName) : Level(_player, _selectLevel, levelName){}
	
	virtual void setup() = 0;
	virtual void update(float deltaTime) = 0;
	virtual void draw() = 0;

	virtual void exit() = 0;

	virtual void repositionMenu() = 0;
protected:
	ofxGuiGroup menu;
};

class MainMenu : public MenuLevel {
public:
	MainMenu(Player& _player, std::function<void(int)> _selectLevel);

	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();

	virtual void repositionMenu();
private:
	FullButton play;
	FullButton quit;
	//std::vector<ofxButton*> buttons;

	void playPressed();
	void quitPressed();
};

class GameOver : public MenuLevel {
public:
	GameOver(Player& _player, std::function<void(int)> _selectLevel);
	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();
	
	virtual void repositionMenu();
private:
	bool won;
	FullButton toMenu;

	void menuPressed();
};

class GameLevel : public Level {
public:
	GameLevel(Player& _player, std::function<void(int)> _selectLevel);
	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();
private:
	bool checkRoomCollision(const glm::vec3& other);
	inline void gameOverSlot() { gameOver = true;};
	
	bool gameOver = false;

	void makeQuad();

	vector<Room*> rooms;
	int interestRooms; // Not including last room

	GrandHall* finalRoom; // Special

	ofCubeMap skybox;
	ofMaterial skyboxMat;

	Terrain terrain;

	GameSound rain;

	ofFbo pixelFbo;
	ofFbo sseFbo;
	
	ofMesh quad;

	ofShader pixelShader;
};