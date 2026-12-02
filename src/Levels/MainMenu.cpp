#include "Levels/Level.h"

MainMenu::MainMenu(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void MainMenu::setup() {
	ofShowCursor();
	menu.setup("Main Menu");
	menu.setPosition(glm::vec3(ofGetWidth()/2.0f - menu.getWidth()/2.0f, ofGetHeight()/2.0f - menu.getHeight()/2.0f, 0));
	menu.setBackgroundColor(ofColor::black);
	menu.disableHeader();

	play.setup(std::string("Play"));
	play.addListener(this, &MainMenu::playPressed);
	play.setTextColor(ofColor::white);
	menu.add(&play);

	quit.setup(std::string("Quit"));
	quit.addListener(this, &MainMenu::quitPressed);
	quit.setTextColor(ofColor::white);
	menu.add(&quit);

}

void MainMenu::update(float deltaTime) {
}

void MainMenu::draw() {
	ofDisableDepthTest();
	ofDrawBitmapString("Whacky Manor", glm::vec3(ofGetWidth()/2.0f - 50.0f, play.getPosition().y - 100.0f, 0.0f));
	ofDrawBitmapString("How to Play:", glm::vec3(ofGetWidth()/2.0f - 50.0f, play.getPosition().y - 75.0f, 0.0f));
	ofDrawBitmapString("Visit each room to unlock the main hall and discover what awaits.", glm::vec3(ofGetWidth()/2.0f - 240.0f, play.getPosition().y - 50.0f, 0.0f));

	menu.draw();
	ofEnableDepthTest();
}

void MainMenu::exit() {
	play.removeListener(this, &MainMenu::playPressed);
	quit.removeListener(this, &MainMenu::quitPressed);
}

void MainMenu::repositionMenu() {
	menu.setPosition(glm::vec3(ofGetWidth()/2.0f - menu.getWidth()/2.0f, ofGetHeight()/2.0f - menu.getHeight()/2.0f, 0));
}

void MainMenu::playPressed() {
	ofLogNotice("MainMenu") << "Play pressed";
	selectLevel(1);
}

void MainMenu::quitPressed() {
	ofLogNotice("MainMenu") << "Quit pressed";
	selectLevel(-1);
}
