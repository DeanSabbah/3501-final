#include "Levels/Level.h"

GameOver::GameOver(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void GameOver::setup() {
	ofShowCursor();

	menu.setup("Game Over");

	toMenu.setup(std::string("Main Menu"));
	toMenu.setTextColor(ofColor::white);
	toMenu.setPosition((ofGetWidth() - toMenu.getWidth()) / 2.0f, (ofGetHeight() - toMenu.getHeight()) / 2.0f);
	toMenu.addListener(this, &GameOver::menuPressed);
	menu.add(&toMenu);

	menu.setPosition(glm::vec3(ofGetWidth() / 2.0f - menu.getWidth() / 2.0f, ofGetHeight() / 2.0f - menu.getHeight() / 2.0f, 0));
	menu.setBackgroundColor(ofColor(0, 0, 0, 0.5));
	menu.disableHeader();
}

void GameOver::update(float deltaTime) {
}

void GameOver::draw() {
	ofDisableDepthTest();
	ofPushStyle();
	ofSetColor(ofColor::red);
	
	string over = "Game Over";
	font.drawString(over, ofGetWidth()/2.0f - font.stringWidth(over)/2.0f, toMenu.getPosition().y - font.stringHeight(over) - 10);

	// ofDrawBitmapString("Game Over", toMenu.getPosition().x + 60, toMenu.getPosition().y + 40);
	
	menu.draw();

	ofPopStyle();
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
