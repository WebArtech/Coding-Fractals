#ifndef emitter_hpp
#define emitter_hpp

#include "ofMain.h"
#include "fractalparticle.hpp"

class Emitter {
public:
	void update();
	void draw();
	
	// Called by ofApp to shoot a new fractal out of the center
	void spawnParticle(int mode, float lineWidth, float pulseSpeed, int maxDepth, int totalPulses);
	
	vector<FractalParticle> fractals;
};

#endif
