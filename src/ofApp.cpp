// Refer to the README.md in the example's root folder for more information on usage
#include "ofApp.h"

//--------------------------------------------------------------
ofApp::ofApp() : player(){
	levels.clear();
}

void ofApp::setup() {
    // ofSetLogLevel(OF_LOG_VERBOSE); // TODO: change to OF_LOG_NOTICE for release
    // ofSetRandomSeed(0);

    for (Level* level : levels) {
        delete level;
    }
    levels.clear();

    player.setNearClip(0.1f);
    player.setFarClip(1000.0f);
    
    ofSetEscapeQuitsApp(false);
    ofxGuiSetFont("Fonts/RubikDistressed-Regular.ttf", fontSize);

    if (framerateFont.load("Fonts/RubikDistressed-Regular.ttf", fontSize)) {
        ofxGuiSetDefaultHeight(framerateFont.getLineHeight() + 3);
    }
    
    framerateFont.load(OF_TTF_SANS, 6 * ofGetWidth()/1280);

	levels.push_back(new MainMenu(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));
    levels.push_back(new WorldLevel(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));
    levels.push_back(new GameOver(player, std::bind(&ofApp::onLevelSelect, this, std::placeholders::_1)));


    pauseMenu.setup();

    onLevelSelect(0); // Start with the main menu
	
	ofBackground(35);
	ofEnableDepthTest();

	ofSetFrameRate(framerate);
    ofLogNotice("ofApp.setup") << "ofApp setup complete.";
}

//--------------------------------------------------------------
void ofApp::update() {
    if (!paused) {
        GameClock::tick(ofGetLastFrameTime());
    	currentLevel->update(GameClock::delta);
	}
}

//--------------------------------------------------------------
void ofApp::draw() {
    currentLevel->draw();

	if (paused) {
		ofDisableDepthTest();
		ofEnableBlendMode(OF_BLENDMODE_ALPHA);
        ofPushStyle();
		ofSetColor(ofColor::black, 128);
		
        ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

		pauseMenu.draw();

        ofPopStyle();
		ofDisableBlendMode();
		ofEnableDepthTest();
	}
    if(drawFramrate) {
        ofDisableDepthTest();
        ofPushStyle();
        ofSetColor(ofColor::green);
        
        char fpsStr[255];
        sprintf(fpsStr, "%.0f", ofGetFrameRate());

        framerateFont.drawString(fpsStr, 10, 30);
        
        ofPopStyle();
        ofEnableDepthTest();
    }
}

void ofApp::onLevelSelect(int index) {
    paused = false;
    if (index == -2) {
        SoundManager::resumeAll();
        ofHideCursor();
        player.resetMouse();
        return;
    }
    if (index == -1) {
        ofLogVerbose("ofApp.onLevelSelect") << "Quitting game.";

        ofExit();
        return;
    }

    if (index < 0 || index > (int)levels.size()) {
        ofLogError("ofApp.onLevelSelect") << "invalid index " << index;
        return;
    }
    ofLogNotice("ofApp.onLevelSelect") << "Switching to level " << index;
	// Exit level if active
    GameClock::reset();
    if (currentLevel) {
        ofLogVerbose("ofApp.onLevelSelect") << "Exiting current level.";
        currentLevel->exit();
    }

	// Load new level
    currentLevel = levels[index];
    if (currentLevel) {
        SoundManager::stopAll();
        player.resetMouse();
        currentLevel->setup();
    }
    ofLogVerbose("ofApp.onLevelSelect") << "Level " << index << " setup complete.";
}


//--------------------------------------------------------------
void ofApp::keyPressed  (int key) {
    switch(key) {
        case OF_KEY_ESC:
            if (!dynamic_cast<MenuLevel*>(currentLevel)) {
                paused = !paused;
                if(paused) {
                    SoundManager::pauseAll();
                    ofShowCursor();
                } else {
                    SoundManager::resumeAll();
                    ofHideCursor();
                    player.resetMouse();
                }
            }
            break;
        case 'e':
            ofLogVerbose("ofApp.keyPressed") << "Action key pressed.";
            if(!paused && currentLevel && !dynamic_cast<MenuLevel*>(currentLevel)) {
                if(player.getAction() ) {
                    player.getAction()();
                }
            }
            break;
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
    mouseMoved(x, y);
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
    // if(currentLevel && !dynamic_cast<MenuLevel*>(currentLevel) && !paused) {
    //     paused = true;
    //     ofShowCursor();
    // }
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {
    // Will be useful if I make a settings menu
    for(Level* l : levels) {
        if(auto m = dynamic_cast<MenuLevel*>(l)) {
            m->repositionMenu();
        }
    }
    pauseMenu.repositionMenu();
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) { 

}

void ofApp::exit() {
    ofLogVerbose("ofApp.exit") << "Exiting ofApp and cleaning up resources.";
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