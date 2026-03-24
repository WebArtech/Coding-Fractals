#include "fractalparticle.hpp"

FractalParticle::FractalParticle() {}

void FractalParticle::setup(int mode, float lineWidth, float pulseSpeed, int maxDepth, int totalPulses) {
	shapeMode = mode;
	currentLineWidth = lineWidth;
	currentPulseSpeed = pulseSpeed;
	targetMaxDepth = maxDepth;
	
	timeAlive = 0.0;
	
	// Calculate exactly how many seconds it takes to complete the requested number of pulses
	// One full sine wave cycle is TWO_PI.
	maxLifespan = (totalPulses * TWO_PI) / currentPulseSpeed;
	age = 0.0;
	
	angle = ofRandom(TWO_PI);
	color = ofColor::fromHsb(ofRandom(255), 200, 255);
}

void FractalParticle::update() {
	timeAlive += ofGetLastFrameTime();
	age = timeAlive / maxLifespan; // 0.0 at center, 1.0 at death
	
	// Fade out smoothly in the last 20% of its life
	if (age > 0.8) {
		color.a = ofMap(age, 0.8, 1.0, 255, 0, true);
	} else {
		color.a = 255;
	}
}

bool FractalParticle::isDead() {
	return age >= 1.0;
}

void FractalParticle::display() {
	ofPushMatrix();
	
	// 1. Calculate distance from center based on Age.
	// It travels 2048 pixels (the edge of the 4K canvas) over its lifespan.
	float distance = ofMap(age, 0.0, 1.0, 0, 2048);
	
	// Add the pulsing surge
	float sinePulse = sin(timeAlive * currentPulseSpeed);
	distance += ofMap(sinePulse, -1, 1, 0, 50);
	
	// Translate to its outward position
	ofTranslate(cos(angle) * distance, sin(angle) * distance);
	
	// 2. Calculate Scale (Starts tiny, grows massive)
	float scale = ofMap(age, 0.0, 1.0, 0.1, 8.0);
	ofScale(scale, scale);
	
	ofSetColor(color);
	
	// 3. EVOLVING COMPLEXITY
	// As age goes from 0 to 1, depth grows from 1 to the slider's max!
	// 3. EVOLVING COMPLEXITY
		int maxDepthForShape = 5; // Fallback
		
		if (shapeMode == 1) maxDepthForShape = 12; // Trees can go deeper safely
		if (shapeMode == 2) maxDepthForShape = 7;  // Snowflakes explode fast
		if (shapeMode == 3) maxDepthForShape = 8;  // Geometric web
		if (shapeMode == 4) maxDepthForShape = 7;  // Sierpinski
		
		// Map the 1-100 GUI slider to the specific shape's maximum safe depth
		int targetDepth = ofMap(targetMaxDepth, 1, 100, 1, maxDepthForShape, true);
		
		// Now grow from 1 up to that specific target depth based on the particle's age
		int evolvingDepth = ceil(ofMap(age, 0.0, 1.0, 1, targetDepth, true));
	int branches = (shapeMode == 2) ? 6 : ((shapeMode == 4) ? 3 : 4);
	float angleStep = 360.0 / branches;
	
	for (int i = 0; i < branches; i++) {
		ofPushMatrix();
		ofRotateDeg(i * angleStep);
		
		// Using length of 100, which gets multiplied by our massive scale
		switch (shapeMode) {
			case 1: drawTree(100, evolvingDepth); break;
			case 2: drawSnowflake(100, evolvingDepth); break;
			case 3: drawGeometricWeb(100, evolvingDepth); break;
			case 4:
				ofNoFill();
				drawSierpinski(ofVec2f(0, -100), ofVec2f(-86.6, 50), ofVec2f(86.6, 50), evolvingDepth);
				break;
		}
		ofPopMatrix();
	}
	ofPopMatrix();
}

// --- FRACTAL MATH ---
// Fractal tree with basic branching. Modify tree fractal here
void FractalParticle::drawTree(float length, int depth) {
	if (depth <= 0) return;
	ofSetLineWidth(currentLineWidth);
	ofDrawLine(0, 0, 0, -length);
	ofTranslate(0, -length);
	ofPushMatrix(); ofRotateDeg(30); drawTree(length * 0.7, depth - 1); ofPopMatrix();
	ofPushMatrix(); ofRotateDeg(-30); drawTree(length * 0.7, depth - 1); ofPopMatrix();
}
// Fractal Snowflake particle controls here!
void FractalParticle::drawSnowflake(float length, int depth) {
	if (depth <= 0) return;
	ofSetLineWidth(currentLineWidth);
	ofDrawLine(0, 0, 0, -length);
	ofTranslate(0, -length);
	ofPushMatrix(); ofRotateDeg(60); drawSnowflake(length * 0.4, depth - 1); ofPopMatrix();
	ofPushMatrix(); ofRotateDeg(-60); drawSnowflake(length * 0.4, depth - 1); ofPopMatrix();
	drawSnowflake(length * 0.7, depth - 1);
}
// Geo web here, try different geometry. try making interactive parts
void FractalParticle::drawGeometricWeb(float length, int depth) {
	if (depth <= 0) return;
	ofSetLineWidth(currentLineWidth);
	ofDrawLine(0, 0, 0, -length);
	ofTranslate(0, -length);
	ofPushMatrix(); ofRotateDeg(90); drawGeometricWeb(length * 0.6, depth - 1); ofPopMatrix();
	ofPushMatrix(); ofRotateDeg(-90); drawGeometricWeb(length * 0.6, depth - 1); ofPopMatrix();
}
// Good old Sierpinkski. Make the famous gasket transform?
void FractalParticle::drawSierpinski(ofVec2f p1, ofVec2f p2, ofVec2f p3, int depth) {
	if (depth <= 0) {
		ofSetLineWidth(currentLineWidth);
		ofDrawTriangle(p1.x, p1.y, p2.x, p2.y, p3.x, p3.y);
		return;
	}
	ofVec2f m12 = (p1 + p2) / 2.0;
	ofVec2f m23 = (p2 + p3) / 2.0;
	ofVec2f m31 = (p3 + p1) / 2.0;
	drawSierpinski(p1, m12, m31, depth - 1);
	drawSierpinski(m12, p2, m23, depth - 1);
	drawSierpinski(m31, m23, p3, depth - 1);
}
