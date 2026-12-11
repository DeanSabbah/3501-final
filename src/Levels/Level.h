#pragma once

#include <ofxGui.h>

#include "GUI/fullButton.h"
#include "GUI/toggle.h"
#include "Player/player.h"
#include "Building/room.h"
#include "Terrain/terrain.h"
#include "utils/gameSound.h"
#include "utils/ofLogModule.h"
#include "utils/globals.h"

class Level {
public:
	Level(Player& _player, std::function<void(int)> _selectLevel) : player(_player), selectLevel(_selectLevel) {
		fontSettings = ofTrueTypeFontSettings("Fonts/RubikDistressed-Regular.ttf", 10 * ofGetWidth()/1280); // Should scale with different resolutions
		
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
private:
	LOG_MODULE("Level")
};

class MenuLevel : public Level {
public:
	MenuLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel){		
		if(titleFont.load("Fonts/RubikDistressed-Regular.ttf", fontSettings.fontSize * 1.6)) {
			LOG_NOTICE << "Title Font loaded";
		} else LOG_ERROR << "Loading title font failed";

		if(smallFont.load("Fonts/RubikDistressed-Regular.ttf", fontSettings.fontSize * 0.7)) {
			LOG_NOTICE << "Small Font loaded";
		} else LOG_ERROR << "Loading small font failed";
	}
	
	void setup() override = 0;
	void update(float deltaTime) override = 0;
	void draw() override = 0;

	void exit() override = 0;

	virtual void repositionMenu() = 0;
protected:
	ofTrueTypeFont titleFont, smallFont;
	ofxGuiGroup menu;
private:
	LOG_MODULE_OVERRIDE("MenuLevel")
};

class MainMenu : public MenuLevel {
public:
	MainMenu(Player& _player, std::function<void(int)> _selectLevel);

	void setup() override;
	void update(float deltaTime) override;
	void draw() override;

	void exit() override;

	void repositionMenu() override;
private:
	LOG_MODULE_OVERRIDE("MainMenu")
	FullButton play;
	FullButton quit;
	Toggle light;
	//std::vector<ofxButton*> buttons;

	void playPressed();
	void quitPressed();
	void lightToggled(bool& on);
};

class GameOver : public MenuLevel {
public:
	GameOver(Player& _player, std::function<void(int)> _selectLevel);
	void setup() override;
	void update(float deltaTime) override;
	void draw() override;

	void exit() override;
	
	void repositionMenu() override;
private:
	LOG_MODULE_OVERRIDE("GameOver")
	bool won;
	FullButton toMenu;

	void menuPressed();
};

class GameLevel : public Level {
public:
	GameLevel(Player& _player, std::function<void(int)> _selectLevel);
	void setup() override;
	void update(float deltaTime) override;
	void draw() override;

	void exit() override;
private:
	LOG_MODULE_OVERRIDE("GameLevel")
	bool checkRoomCollision(const glm::vec3& other);
	inline void gameOverSlot() { gameOver = true;};
	
	bool gameOver = false;

	void makeQuad();

	vector<Room*> rooms;
	int interestRooms; // Not including last room

	GrandHall* finalRoom; // Special
	// LightningRoom* lightRoom; // Has a screen space effect
	const ofShader* sseShader = nullptr;

	ofCubeMap skybox;
	ofMaterial skyboxMat;

	Terrain terrain;

	GameSound rain;

	ofFbo pixelFbo;
	ofFbo sseFbo;
	
	ofMesh quad;

	ofShader pixelShader;

	// CallBacks
	std::function<void()> setSseUniforms;
};