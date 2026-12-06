#include "Levels/Level.h"

MainMenu::MainMenu(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void MainMenu::setup() {
	ofShowCursor();

	menu.setup("Main Menu");

	play.setup(std::string("Play"));
	play.addListener(this, &MainMenu::playPressed);
	play.setTextColor(ofColor::white);
	menu.add(&play);

	quit.setup(std::string("Quit"));
	quit.addListener(this, &MainMenu::quitPressed);
	quit.setTextColor(ofColor::white);
	menu.add(&quit);
	
	menu.setPosition(glm::vec3(ofGetWidth()/2.0f - menu.getWidth()/2.0f, ofGetHeight()/2.0f - menu.getHeight()/2.0f, 0));
	menu.setBackgroundColor(ofColor::black);
	menu.disableHeader();

}

void MainMenu::update(float deltaTime) {
}

void MainMenu::draw() {
	ofDisableDepthTest();

	string title = "Whacky Manor";
	string instructions = "How to Play:";
	string instructionsPart2 = "Visit each room to unlock the main hall and discover what awaits.";
	
	float stringHeight = font.stringHeight(title);
	ofPushStyle();
	ofSetColor(ofColor::crimson);
	font.load("Fonts/RubikDistressed-Regular.ttf", fontSettings.fontSize * 1.6);
	font.drawString(title, ofGetWidth()/2.0f - font.stringWidth(title)/2.0f, play.getPosition().y - 3 * stringHeight * 1.6 - 30);
	font.load(fontSettings);
	ofPopStyle();

	font.drawString(instructions, ofGetWidth()/2.0f - font.stringWidth(instructions)/2.0f, play.getPosition().y - 2 * font.stringHeight(title) -10);
	font.drawString(instructionsPart2, ofGetWidth()/2.0f - font.stringWidth(instructionsPart2)/2.0f, play.getPosition().y - font.stringHeight(title) -5);
	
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
