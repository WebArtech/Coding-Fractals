#include "ofMain.h"
#include "ofApp.h"


int main( ){
	ofGLWindowSettings settings;
	// Set the window to 1024x1024 (1/4th of our 4096 canvas)
	settings.setSize(1024, 1024);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
