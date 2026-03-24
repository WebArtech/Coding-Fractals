#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "emitter.hpp"

class ofApp : public ofBaseApp{
public:
	void setup();
	void update();
	void draw();

	Emitter emitter;
	ofFbo highResCanvas;
	float lastSpawnTime;

	// --- GUI ---
	ofxPanel gui;
	ofParameter<int> fractalMode;
	ofParameter<float> lineWidthSlider;
	ofParameter<float> pulseSpeedSlider;
	ofParameter<int> fractalDepthSlider;
	ofParameter<int> lifespanPulses;
	ofParameter<float> spawnRate; // How often a new one shoots out
};
