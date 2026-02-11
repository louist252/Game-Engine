//#pragma once
//#include "../include/entity.h"
//
//class RectEntity : public Entity {
//public:
//	Vector2D size;
//	Velocity velocity = {0, 0 ,0};
//	//SDL_FRect rect = { position.x, position.y, xSize, ySize }; // {x position, y position, x size, y size}
//	SDL_Color color = { 255, 255, 255, 255 }; // Color for the rectangle
//	SDL_Texture* texture = nullptr; // Texture for the rectangle(if there is one)
//	int currentFrame = 0; // Which frame the animation is on(if there is one)
//	int frameNum = 1; // How many frames in the animation
//
//	/*SDL_FRect createRect() {
//		Vector2D position = position;
//		Vector2D size = GetSize();
//		return SDL_FRect{position.x, position.y, size.x, size.y};
//	}*/
//
//	void SetSize(Vector2D size);
//	Vector2D GetSize();
//	void setTexture(SDL_Renderer* renderer, const char* file);
//	void Render(SDL_Renderer* renderer) override;
//};