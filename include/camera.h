#pragma once
#include "structs.h"

class Camera {
public:
	void SetCameraPosition(Vector2D newPos);
	Vector2D GetCameraPosition();

private:
	Vector2D position{ 0.0f, 0.0f };
};