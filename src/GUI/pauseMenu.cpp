#include "GUI/pauseMenu.h"

PauseMenu::PauseMenu(std::function<void(int)> _selectLevel) : selectLevel(_selectLevel) {
	// setup();
}

void PauseMenu::setup() {
	ofxGuiGroup::setup("Pause Menu");
	setPosition(glm::vec3(ofGetWidth()/2.0f - getWidth()/2.0f, ofGetHeight()/2.0f - getHeight()/2.0f, 0));
	setBackgroundColor(ofColor(0, 0, 0, 0.5));
	disableHeader();

	resume = FullButton();
	resume.setup("Resume Game");
	resume.addListener(this, &PauseMenu::onResume);
	resume.setTextColor(ofColor::white);
	add(&resume);

	mainMenu = FullButton();
	mainMenu.setup("Quit to Menu");
	mainMenu.addListener(this, &PauseMenu::onMainMenu);
	mainMenu.setTextColor(ofColor::white);
	add(&mainMenu);

	quit = FullButton();
	quit.setup("Quit Game");
	quit.addListener(this, &PauseMenu::onQuit);
	quit.setTextColor(ofColor::white);
	add(&quit);
}

void PauseMenu::exit() {
	ofLogVerbose("PauseMenu") << "Exiting PauseMenu and cleaning up resources.";

	resume.removeListener(this, &PauseMenu::onResume);
	mainMenu.removeListener(this, &PauseMenu::onMainMenu);
	quit.removeListener(this, &PauseMenu::onQuit);
}

void PauseMenu::repositionMenu() {
	setPosition(glm::vec3(ofGetWidth()/2.0f - getWidth()/2.0f, ofGetHeight()/2.0f - getHeight()/2.0f, 0));
}

void PauseMenu::onResume() {
	ofLogNotice("PauseMenu") << "Resuming game.";

	selectLevel(-2);
}

void PauseMenu::onMainMenu() {
	ofLogNotice("PauseMenu") << "Returning to main menu.";
	
	selectLevel(0);
}

void PauseMenu::onQuit() {
	ofLogNotice("PauseMenu") << "Quitting game.";

	selectLevel(-1);
}