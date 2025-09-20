#include "../include/time.h"

Time::Time(Time* anchor, double timeScale){
	this.anchor = anchor;
	this.timeScale = timeScale;
	startTime = anchor->GetTick();
	lastTick = startTime;
	
}

Time::Time() {
	startTime = std::chrono::high_resolution_clock::now();
	lastTick = startTime;
}

int64_t Time::GetTime() {
	m.lock();

	m.unlock();

	return lastTic;
}

void Time::Update() {
	if (!paused) {
		auto currentTime = std::chrono::high_resolution_clock::now();
		deltaT = (currentTime - lastTic) / 1e+9.0;
		lastTic = currentTime;
	}
}


void Time::Pause() {
	m.lock();
	if (!paused) {
		paused = true;
		lastPausedTime = lastTic;
	}
	m.unlock();
}

void Time::Continue() {
	m.lock();
	if (paused) {
		paused = false;
		elapsedPauseTime = lastTic - lastPausedTime;
	}
	m.unlock();
}


