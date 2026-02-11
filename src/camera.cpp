#include "../include/camera.h"

void Camera::SetCameraPosition(Vector2D newPos) {
	position = newPos;
}

Vector2D Camera::GetCameraPosition() {
	return position;
}