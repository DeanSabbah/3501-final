#include "Levels/Level.h"

MainMenu::MainMenu(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void MainMenu::setup() {
	ofShowCursor();
	menu.setup("Main Menu");
	menu.setPosition(glm::vec3(ofGetWidth()/2 - menu.getWidth()/2, ofGetHeight()/2 - menu.getHeight()/2, 0));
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
	ofDrawBitmapString("Whacky Mannor", play.getPosition() - glm::vec3(-40.0f, 100.0f, 0.0f));
	ofDrawBitmapString("How to Play:", play.getPosition() - glm::vec3(-50.0f, 75.0f, 0.0f));
	ofDrawBitmapString("Visit each room to unlock the main hall and discover what awaits.", play.getPosition() - glm::vec3(140.0f, 55.0f, 0.0f));

	menu.draw();
	ofEnableDepthTest();
}

void MainMenu::exit() {
	play.removeListener(this, &MainMenu::playPressed);
	quit.removeListener(this, &MainMenu::quitPressed);
}

void MainMenu::playPressed() {
	ofLogNotice("MainMenu") << "Play pressed" << std::endl;
	selectLevel(1);
}

void MainMenu::quitPressed() {
	ofLogNotice("MainMenu") << "Quit pressed" << std::endl;
	selectLevel(-1);
}
