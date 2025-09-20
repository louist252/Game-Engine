#include "../include/engine.h"

Engine::Engine(int windowWidth, int windowHeight) {
	// Initialize the SDL library
	if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return;
    }

    window = SDL_CreateWindow("Group16_GameEngineProject", windowWidth, windowHeight, 0);
    if (!window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        SDL_Quit();
        return;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
	if (!renderer) {
		SDL_Log("Couldn't create renderer: %s", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return;
	}

}

Engine::~Engine() {
	if (renderer) {
		SDL_DestroyRenderer(renderer);
	}
	if (window) {
		SDL_DestroyWindow(window);
	}

	eManager.clearEntities();
}

bool Engine::isRunning() {
	return running;
}

SDL_Renderer *Engine::GetRenderer() {
	return renderer;
}

RectEntity& Engine::CreateEntity(float xPos, float yPos, float xSize, float ySize) {
	return eManager.createEntity(xPos, yPos, xSize, ySize);
}

void Engine::DestroyEntity(RectEntity& destroyingEntity) {
	return eManager.destroyEntity(destroyingEntity);
}


void Engine::applyPhysics(std::vector<std::unique_ptr<RectEntity>>& entities)
{
	for (auto& entity : entities) {
		Physics::applyGravity(*entity);
	}
}


void Engine::Clear() {
	// Set Background color to blue
	SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
	// Clear screen
	SDL_RenderClear(renderer);
}

void Engine::Update() {
	// Handle event of window close i.e. quit
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT) {
			running = false;
		}
	}

	Clear();

	applyPhysics(eManager.getEntityList());

	timeManager.Update();

	eManager.resolveCollisions();

	eManager.renderAll(renderer);

	SDL_RenderPresent(renderer);
}


