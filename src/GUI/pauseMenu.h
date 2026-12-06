#pragma once

#include <ofMain.h>
#include <ofxGui.h>
#include "GUI/fullButton.h"
#include <functional>

class PauseMenu : public ofxGuiGroup {
public:
	PauseMenu(std::function<void(int)> _selectLevel);

	void setup();

	void exit();

	void repositionMenu();
private:
	const std::function<void(int)> selectLevel;

	FullButton resume;
	FullButton mainMenu;
	FullButton quit;

	void onResume();
	void onMainMenu();
	void onQuit();
};