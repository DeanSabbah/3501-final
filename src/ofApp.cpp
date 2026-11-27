// Refer to the README.md in the example's root folder for more information on usage

#include "ofApp.h"
#include "ofColor.h"


//--------------------------------------------------------------
ofApp::ofApp() : player(){
	levels.clear();
	setup();
}

void ofApp::setup() {
    ofSetEscapeQuitsApp(false);
    ofxGuiSetFont(OF_TTF_SANS, 14, true, true);

	levels.push_back(new MainMenu(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));
    levels.push_back(new WorldLevel(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));
    levels.push_back(new GameOver(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));
    levels.push_back(new Loader(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));

    onLevelSelect(levels.size() - 1); // Start with the loader level
	
	ofBackground(0); // black background
	ofEnableDepthTest(); // enable visibility testing

	ofSetFrameRate(framerate);
}

//--------------------------------------------------------------
void ofApp::update() {
    if (!paused) {
    	currentLevel->update(1.0f / framerate);
	}
}

//--------------------------------------------------------------
void ofApp::draw() {
    if (paused) {
        ofSetColor(ofColor::gray); // Add gray tinge when paused
	}
	
	currentLevel->draw();

    if (paused) {
		// Draw pause menu on top
        ofDisableDepthTest();
        glDepthMask(GL_TRUE);
        pauseMenu.draw();
        ofEnableDepthTest();
    }

	// Reset colour
    ofSetColor(ofColor::white);
}

void ofApp::onLevelSelect(int index) {
    paused = false;
    if (index == -2) {
        ofHideCursor();
        player.resetMouse();
        return;
    }
    if (index == -1) {
        ofExit();
        return;
    }

    if (index < 0 || index > (int)levels.size()) {
        ofLogError() << "onLevelSelect: invalid index " << index;
        return;
    }

	// Exit level if active
    if (currentLevel) {
        currentLevel->exit();
    }

	// Load new level
    currentLevel = levels[index];
    if (currentLevel) {
        player.resetMouse();
        currentLevel->setup();
    }
}


//--------------------------------------------------------------
void ofApp::keyPressed  (int key) {
    if (key == OF_KEY_ESC && !dynamic_cast<MenuLevel*>(currentLevel)) {
        paused = !paused;
    }
    if(paused) {
        ofShowCursor();
    } else {
        ofHideCursor();
        player.resetMouse();
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased  (int key) {

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ) {
    if(currentLevel && !dynamic_cast<MenuLevel*>(currentLevel) && !paused)
        player.mouseMoved(x, y);
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) { 

}

void ofApp::exit() {
    if (currentLevel) {
        currentLevel->exit();
    }
    for (auto L : levels) {
        if (L) {
            delete L;
        }
    }
    pauseMenu.exit();
    levels.clear();
}