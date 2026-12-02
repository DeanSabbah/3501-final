#pragma once

#include <ofMain.h>
#include <ofxGui.h>
#include <functional>

class PauseMenu : public ofxGuiGroup {
public:
	PauseMenu(std::function<void(int)> _selectLevel);

	void setup();

	void exit();

	void repositionMenu();
private:
	const std::function<void(int)> selectLevel;

	ofxButton resume;
	ofxButton mainMenu;
	ofxButton quit;

	void onResume();
	void onMainMenu();
	void onQuit();
};