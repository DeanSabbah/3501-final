#pragma once

#include <functional>
#include <ofxGui.h>
#include <ofParameter.h>

#include "Player/player.h"
#include "Building/room.h"

class Level {
public:
	Level(Player& _player, std::function<void(int)> _selectLevel) : player(_player), selectLevel(_selectLevel) {}

	virtual void setup() = 0;
	virtual void update(float deltaTime) = 0;
	virtual void draw() = 0;

	virtual void exit() = 0;

protected:
	float bounds = 1000.0f;

	ofShader lightShader;

	Player& player;

	const std::function<void(int)> selectLevel;

	ofFbo fbo;          // framebuffer for first pass
	ofMesh quad;

	ofSoundPlayer growSound;
	ofSoundPlayer absorbedSound;
};

class MenuLevel : public Level {
public:
	MenuLevel(Player& _player, std::function<void(int)> _selectLevel) : Level(_player, _selectLevel){}
	
	virtual void setup() = 0;
	virtual void update(float deltaTime) = 0;
	virtual void draw() = 0;

	virtual void exit() = 0;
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
private:
	ofxButton play;
	ofxButton quit;
	//std::vector<ofxButton*> buttons;

	void playPressed();
	void quitPressed();
};

class Loader : public MenuLevel {
public:
	Loader(Player& _player, std::function<void(int)> _selectLevel);
	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();
private:
};

class GameOver : public MenuLevel {
public:
	GameOver(Player& _player, std::function<void(int)> _selectLevel);
	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();
private:
	bool won;
	ofxButton toMenu;

	void menuPressed();
};

class WorldLevel : public Level {
public:
	WorldLevel(Player& _player, std::function<void(int)> _selectLevel);
	virtual void setup();
	virtual void update(float deltaTime);
	virtual void draw();

	virtual void exit();
private:
	vector<ofSpherePrimitive*> spheres;
};