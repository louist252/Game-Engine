#include <chrono>
#include <thread>
#include <mutex>

class Time {
public:
	Time(Time* anchor, double timeScale); // Probably game time
	Time(); // Probably engine time

	void SetTimeScale(double timeScale) { this.timeScale = timeScale };
	double GetTimeScale() const { return timeScale };
	int64_t GetTime();
	double GetDeltaTime() const { return deltaT };

	void Pause();
	void Continue();
	void Update();


private:
	Time anchor;
	double timeScale = 1.0;
	int64_t lastTic;
	double deltaT;
	std::Mutex m;
	bool paused = false;
	int64_t elapsedPauseTime;
	int64_t lastPausedTime;
	int64_t startTime;


}