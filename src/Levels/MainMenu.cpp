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

	// TODO: Move this to dedicated settings menu
	light.setup(Globals::flashingSensitivity);
	light.addListener(this, &MainMenu::lightToggled);
	light.setName("Light sensitivity mode");
	light.setTextColor(ofColor::white);
	menu.add(&light);
	
	menu.setWidthElements(light.getMinWidth());
	menu.setPosition(glm::vec3(ofGetWidth()/2.0f - menu.getWidth()/2.0f, ofGetHeight()/2.0f - menu.getHeight()/2.0f, 0));
	menu.setBackgroundColor(ofColor::black);
	menu.setDefaultTextPadding(0);
	menu.disableHeader();
}

void MainMenu::update(float deltaTime) {
}

void MainMenu::draw() {
	ofDisableDepthTest();

	string title = "Whacky Manor";
	string instructions = "How to Play:";
	string instructionsPart2 = "Visit each room to unlock the main hall and discover what awaits.";
	
	ofPushStyle();
	ofSetColor(ofColor::crimson);
	titleFont.drawString(title, ofGetWidth()/2.0f - titleFont.stringWidth(title)/2.0f, play.getPosition().y - 3 * titleFont.getLineHeight() - 30);
	ofPopStyle();

	font.drawString(instructions, ofGetWidth()/2.0f - font.stringWidth(instructions)/2.0f, play.getPosition().y - 2 * font.getLineHeight() -10);
	font.drawString(instructionsPart2, ofGetWidth()/2.0f - font.stringWidth(instructionsPart2)/2.0f, play.getPosition().y - font.getLineHeight() -5);
	
	menu.draw();
	ofEnableDepthTest();
}

void MainMenu::exit() {
	play.removeListener(this, &MainMenu::playPressed);
	quit.removeListener(this, &MainMenu::quitPressed);
	light.removeListener(this, &MainMenu::lightToggled);
}

void MainMenu::repositionMenu() {
	menu.setPosition(glm::vec3(ofGetWidth()/2.0f - menu.getWidth()/2.0f, ofGetHeight()/2.0f - menu.getHeight()/2.0f, 0));
}

void MainMenu::playPressed() {
	LOG_NOTICE << "Play pressed";
	selectLevel(1);
}

void MainMenu::quitPressed() {
	LOG_NOTICE << "Quit pressed";
	selectLevel(-1);
}

void MainMenu::lightToggled(bool& on) {
	Globals::flashingSensitivity = on;
}
