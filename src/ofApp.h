// Refer to the README.md in the example's root folder for more information on usage

#pragma once

#include <ofLog.h>
#include <vector>

#include "Levels/Level.h"
#include "Player/player.h"
#include "GUI/pauseMenu.h"
#include "utils/gameClock.h"
#include "utils/ofLogModule.h"

const int DEFAULT_FRAMERATE = 0;

class ofApp : public ofBaseApp {
	public:
		ofApp();

		void setup();
		void update();
		void draw();

		void onLevelSelect(int index);

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);		

		void exit();
	private:
		LOG_MODULE("ofApp")
		int framerate = DEFAULT_FRAMERATE;

		std::vector<Level*> levels;
		Level* currentLevel = nullptr;

		Player player;

		PauseMenu pauseMenu = PauseMenu(std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1));

		bool paused = false;

		float fontSize = 10.0f * ofGetWidth()/1280.0f;

		// keys
		char forwardKey = 'w', backwardKey = 's', leftKey = 'a', rightKey = 'd', actionKey = 'e';

		ofTrueTypeFont framerateFont;
		bool drawFramrate = true; // TODO: Set to false by default for release
};
	
