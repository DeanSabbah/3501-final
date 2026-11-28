#include "Levels/Level.h"

Loader::Loader(Player& _player, std::function<void(int)> _selectLevel) : MenuLevel(_player, _selectLevel) {
	//setup();
}

void Loader::setup() {
	ofDisableDepthTest();
}

void Loader::update(float deltaTime) {
		selectLevel(0);
}

void Loader::draw() {
}

void Loader::exit() {
}