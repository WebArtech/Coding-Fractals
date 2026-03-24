#ifndef FractalParticle_hpp
#define FractalParticle_hpp

#include "ofMain.h"

class FractalParticle {
public:
	FractalParticle();
	
	// Spawns the particle with all the current GUI settings
	void setup(int mode, float lineWidth, float pulseSpeed, int maxDepth, int totalPulses);
	void update();
	void display();
	
	bool isDead();

private:
	void drawTree(float length, int depth);
	void drawSnowflake(float length, int depth);
	void drawGeometricWeb(float length, int depth);
	void drawSierpinski(ofVec2f p1, ofVec2f p2, ofVec2f p3, int depth);

	// Particle state
	float timeAlive;
	float maxLifespan;
	float age; // Goes from 0.0 (birth) to 1.0 (death)
	float angle;
	ofColor color;
	
	// Captured GUI settings
	int shapeMode;
	float currentLineWidth;
	float currentPulseSpeed;
	int targetMaxDepth;
};

#endif
