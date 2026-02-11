#pragma once
#include <chrono>
#include <thread>
#include <mutex>

class Time {
public:
	Time(Time* anchor, double tic); // Probably game time

	int64_t GetTime(); // Get amount of ticks that passed since start
	double GetDeltaTime(); // Get the delta time of the timeline(difference in time between GetTime calls
	int64_t GetCurrentTime(); // Get the current time in nanoseconds since the beginning
	int64_t GetTicNS(); // Get the tic in nanoseconds of the timeline
	double GetTic(); // Get the tic of the timeline
	void ChangeScale(double scale);
	void Pause();
	bool isPaused();
	void Continue();

private:
	Time* anchor; // Which anchor the the timelines tics are based on
	double orgTic; // Units of anchor timeline per step
	double currentTic;
	int64_t orgTicNS;
	int64_t currentTicNS; // Tic converted to nanoseconds
	int64_t currentTime;
	double deltaT;
	std::mutex m; // Engine is multithreaded so use mutex to be thread safe
	bool paused = false; // Is the timeline current paused
	int64_t elapsedPauseTime = 0; // Amount of time that has elapsed since being paused
	int64_t lastPausedTime; // Time when the timeline was paused
	int64_t startTime; // the current time of the anchor when created
	int64_t lastTime;
	const int64_t ns = 1'000'000'000LL;
};