#include "../include/rectentity.h"

void RectEntity::setTexture(SDL_Renderer* renderer, const char* file)
{
	 texture = IMG_LoadTexture(renderer, file);
}

void RectEntity::Render(SDL_Renderer* renderer) {
	// Create the rectangle that will be rendered on the screen
    SDL_FRect rect = createRect();
	if (!texture) { // If no texture was found, just display it's color
		SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(renderer, &rect);
	} else { // If a texture was found, get the texture size and render the texture on the rectangle
		float texW = 0.0f;
		float texH = 0.0f;
		SDL_GetTextureSize(texture, &texW, &texH);

		float frameWidth = texW / frameNum;
		SDL_FRect sourceRectangle = { // Rectangle that captures a part of the image.
			frameWidth * currentFrame,
			0,
			frameWidth,
			texH
		};
		SDL_RenderTexture(renderer, texture, &sourceRectangle, &rect);
	}
}