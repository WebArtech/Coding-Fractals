//Created by Aaron WL Jones- Dievolve.com based on
// Example Created by Luisa Pinzon
// With help from Gemini 3 pro
// The goal of this program is to make an interactive visualization tool with fractals and other generative tools.
// Designed to scale up to 4096 by 4096 for full dome.
// This program creates a working testing environment to develop the interactive visuals


#include "ofApp.h"

void ofApp::setup(){
	ofSetFrameRate(60);
	ofBackground(0);
	
	// Allocate the 4K GPU Canvas
	highResCanvas.allocate(4096, 4096, GL_RGBA);
	
	// Setup GUI with your requested thresholds
	gui.setup("Fractal Controls");
	gui.add(fractalMode.set("Fractal Shape", 1, 1, 4));
	gui.add(lineWidthSlider.set("Line Width", 0.1, 0.01, 5)); // line width can be changed for different renders and should get music input
	gui.add(pulseSpeedSlider.set("Pulse Speed", 4.0, 1.0, 15.0));
	gui.add(fractalDepthSlider.set("Fractal Intensity", 5, 1, 100)); // this is the most effective slider that will ramp up complexity on fractals. Careful in the higher ranges because it is processor intensive.
	gui.add(lifespanPulses.set("Lifespan (Pulses)", 3, 1, 10));
	gui.add(spawnRate.set("Spawn Rate (Sec)", 0.5, 0.1, 2.0));
	
	lastSpawnTime = ofGetElapsedTimef();
}

void ofApp::update(){
	// Automatically shoot out new fractals based on the Spawn Rate slider
	float currentTime = ofGetElapsedTimef();
	if (currentTime - lastSpawnTime > spawnRate.get()) {
		emitter.spawnParticle(
			fractalMode.get(),
			lineWidthSlider.get(),
			pulseSpeedSlider.get(),
			fractalDepthSlider.get(),
			lifespanPulses.get()
		);
		lastSpawnTime = currentTime;
	}
	
	emitter.update();
}

void ofApp::draw(){
	// 1. Draw to the High Res FBO
	highResCanvas.begin();
	// Wipe the canvas with black, keeping a tiny bit of trail effect
	ofSetColor(0, 0, 0, 50);
	ofDrawRectangle(0, 0, 4096, 4096);
	
	ofPushMatrix();
	ofTranslate(2048, 2048); // Move origin to the absolute center of the 4K canvas
	emitter.draw();
	ofPopMatrix();
	
	highResCanvas.end();
	
	// 2. Draw the FBO to the screen at 1/4 size (1024x1024)
	ofSetColor(255);
	highResCanvas.draw(0, 0, 1024, 1024);
	
	// 3. Draw GUI on top
	gui.draw();
}
