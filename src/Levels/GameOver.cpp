#include "Levels/Level.h"

GameOver::GameOver(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void GameOver::setup() {
	ofShowCursor();

	menu.setup("Game Over");
	menu.setPosition(glm::vec3(ofGetWidth() / 2.0f - menu.getWidth() / 2.0f, ofGetHeight() / 2.0f - menu.getHeight() / 2.0f, 0));
	menu.setBackgroundColor(ofColor(0, 0, 0, 0.5));
	menu.disableHeader();

	//player.setPosition(glm::vec3(0, 0, 0));
	//player.setOrientation(glm::vec3(0));

	toMenu.setup(std::string("Main Menu"));
	toMenu.setTextColor(ofColor::white);
	toMenu.setPosition((ofGetWidth() - toMenu.getWidth()) / 2.0f, (ofGetHeight() - toMenu.getHeight()) / 2.0f);
	toMenu.addListener(this, &GameOver::menuPressed);
	menu.add(&toMenu);
}

void GameOver::update(float deltaTime) {
}

void GameOver::draw() {
	ofDisableDepthTest();
	ofDrawBitmapString("Game Over", toMenu.getPosition().x + 60, toMenu.getPosition().y + 40);
	menu.draw();
	ofEnableDepthTest();
}

void GameOver::exit() {
	ofLogVerbose("GameOver") << "Exiting GameOver and cleaning up resources.";

	toMenu.removeListener(this, &GameOver::menuPressed);
}

void GameOver::repositionMenu() {
	menu.setPosition(glm::vec3(ofGetWidth() / 2.0f - menu.getWidth() / 2.0f, ofGetHeight() / 2.0f - menu.getHeight() / 2.0f, 0));
}

void GameOver::menuPressed() {
	ofLogNotice("GameOver") << "Returning to main menu.";

	selectLevel(0);
}
