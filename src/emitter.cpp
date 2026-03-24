#include "emitter.hpp"

void Emitter::update() {
	// Loop backwards so we can safely delete dead particles
	for (int i = fractals.size() - 1; i >= 0; i--) {
		fractals[i].update();
		
		if (fractals[i].isDead()) {
			fractals.erase(fractals.begin() + i);
		}
	}
}

void Emitter::draw() {
	for (int i = 0; i < fractals.size(); i++) {
		fractals[i].display();
	}
}

void Emitter::spawnParticle(int mode, float lineWidth, float pulseSpeed, int maxDepth, int totalPulses) {
	FractalParticle f;
	f.setup(mode, lineWidth, pulseSpeed, maxDepth, totalPulses);
	fractals.push_back(f);
}
