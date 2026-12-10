// Refer to the README.md in the example's root folder for more information on usage

#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main( ){
	//Use ofGLFWWindowSettings for more options like multi-monitor fullscreen
	ofGLWindowSettings settings;
	// Use the programmable (core profile) renderer so custom shader attributes
	// (position/color/normal/texcoord) are bound to OF's vertex data
	settings.setGLVersion(3, 3);
	settings.title = "Whacky Manor"; // Working title, might not change 😭
	settings.setSize(1920, 1080);
	settings.windowMode = OF_FULLSCREEN;
	
	auto window = ofCreateWindow(settings);

	ofRunApp(window, make_shared<ofApp>());
	ofRunMainLoop();

}
