#include "../include/time.h"
#include <cmath>
#include <cstdio>

Time::Time(Time* newAnchor, double tic){
	anchor = newAnchor;
	orgTic = tic;
	currentTic = tic;

	double ns_per_tic;
	if (anchor) {
		currentTicNS = static_cast<int64_t>(std::llround(static_cast<double>(anchor->GetTicNS()) / orgTic));
		startTime = anchor->GetCurrentTime();
		currentTime = startTime;
	}
	else {
		ns_per_tic = static_cast<double>(ns) / tic;
		startTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
		currentTime = startTime;
		currentTicNS = static_cast<int64_t>(std::llround(ns_per_tic));
	}

	orgTicNS = currentTicNS;
	lastTime = currentTime;
}

void Time::ChangeScale(double scale) {
	std::lock_guard<std::mutex> lock(m);

	currentTic = orgTic * scale;

	// Convert the original tic ns to double so we can manipulate it with scale
	double baseNS = static_cast<double>(orgTicNS);
	double newNS = baseNS / scale;

	// Turn it back into an integer
	currentTicNS = static_cast<int64_t>(std::llround(newNS));
	lastTime = currentTime;
}

int64_t Time::GetTime() {
	std::lock_guard<std::mutex> lock(m);

	int64_t adjustedTime;

	if (anchor) {
		if (!isPaused()) {
			currentTime = anchor->GetCurrentTime();
		}
	}
	else {
		if (!isPaused()) {
			currentTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
		}
	}

	deltaT = static_cast<double>(currentTime - lastTime) / static_cast<double>(ns);
	lastTime = currentTime;

	return (currentTime - startTime - elapsedPauseTime) / currentTicNS;
}

int64_t Time::GetCurrentTime() {
	return currentTime;
}

double Time::GetDeltaTime() {
	return deltaT;
}

int64_t Time::GetTicNS() {
	return currentTicNS;
}

double Time::GetTic() {
	return currentTic;
}

void Time::Pause() {
	std::lock_guard<std::mutex> lock(m);
	if (!isPaused()) {
		paused = true;
		lastPausedTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();;
		currentTime = lastPausedTime;
	}
}

void Time::Continue() {
	std::lock_guard<std::mutex> lock(m);
	if (isPaused()) {
		currentTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
		paused = false;
		elapsedPauseTime += currentTime - lastPausedTime;
	}
}

bool Time::isPaused() {
	if (anchor) {
		return paused || anchor->isPaused();
	}
	else {
		return paused;
	}
}


