#include "Game.h"
#include "../Logger/Logger.h"
#include "../ECS/ECS.h"
#include "../Components/TransformComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Systems/MovementSystem.h"
#include "../Systems/RenderSystem.h"
#include <SDL.h>
#include <SDL_image.h>
#include <glm/glm.hpp>
#include <iostream>

Game::Game() {
	_isRunning = false;	
	registry = std::make_unique<Registry>(); // registry = new Registry(); - replaced with smart pointer
	Logger::Log("Game constructor called!");
}

Game::~Game() {
	Logger::Log("Game deconstructor called!");
}

void Game::Initialize() {
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		Logger::Err("Error initializing SDL!");
		return;
	}
	
	// Create a new window
	//_window = SDL_CreateWindow("KodaEngine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_BORDERLESS);	
	SDL_DisplayMode displayMode;
	SDL_GetCurrentDisplayMode(0, &displayMode);
	_windowWidth = displayMode.w;
	_windowHeight = displayMode.h;
	_window = SDL_CreateWindow(
		NULL, 
		SDL_WINDOWPOS_CENTERED, 
		SDL_WINDOWPOS_CENTERED, 
		_windowWidth, 
		_windowHeight, 
		0
	);
	if (!_window)
	{
		Logger::Err("Error creating SDL window.");
		return;
	}

	// Create a new renderer
	_renderer = SDL_CreateRenderer(_window, -1, 0);
	if (!_renderer)
	{
		Logger::Err("Error creating SDL renderer.");
		return;
	}

	// Set the window to true fullscreen via video mode instead of using a fake fullscreen method
	SDL_SetWindowFullscreen(_window, SDL_WINDOW_FULLSCREEN);
	//SDL_SetWindowFullscreen(_window, SDL_WINDOW_FULLSCREEN_DESKTOP);

	_isRunning = true;
}

void Game::Run() {
	Setup();
	while (_isRunning)
	{
		ProcessInput();
		Update();
		Render();
	}
}

void Game::ProcessInput() {
	SDL_Event sdlEvent;
	// passes in a reference(&) to sdlEvent instead of entire event struct
	while (SDL_PollEvent(&sdlEvent)) {
		switch (sdlEvent.type)
		{
			case SDL_QUIT:
				// if user closes the window, exit the game loop
				_isRunning = false;
				break;
			case SDL_KEYDOWN:
				// if user presses the escape key, exit the game loop
				if (sdlEvent.key.keysym.sym == SDLK_ESCAPE)
				{
					_isRunning = false;
				}
				break;
			default:
				break;
		}
	}; 

}

void Game::Setup() {
	// Initialize game objects...
	
	// Add the systems that need to be processed in our game
	registry->AddSystem<MovementSystem>();
	registry->AddSystem<RenderSystem>();
	
	// Create entities and add components to them
	Entity tank = registry->CreateEntity();
	tank.AddComponent<TransformComponent>(glm::vec2(10.0, 30.0), glm::vec2(1.0, 1.0), 0.0);
	tank.AddComponent<RigidBodyComponent>(glm::vec2(40.0, 0.0));
	tank.AddComponent<SpriteComponent>(10,10);

	Entity truck = registry->CreateEntity();
	truck.AddComponent<TransformComponent>(glm::vec2(50.0, 100.0), glm::vec2(1.0, 1.0), 0.0);
	truck.AddComponent<RigidBodyComponent>(glm::vec2(0.0, 50.0));
	truck.AddComponent<SpriteComponent>(10, 50);

	// Remove a component from an entity
	//tank.RemoveComponent<TransformComponent>();
}

void Game::Update() {
	// TODO: 1 - (Inefficient Way) If we are too fast (compare current time with previous one), waste some time until we reach the MILLISECS_PER_FRAME mark
	//while(!SDL_TICKS_PASSED(SDL_GetTicks(), _millisecsPreviousFrame + MILLISECS_PER_FRAME));
	
	// 2 - (More Efficient Way) Caps frame rate
	int timeToWait = MILLISECS_PER_FRAME - (SDL_GetTicks() - _millisecsPreviousFrame);
	if (timeToWait > 0 && timeToWait <= MILLISECS_PER_FRAME)
	{
		SDL_Delay(timeToWait); // wait until we reach the MILLISECS_PER_FRAME mark
	}

	// Delta Time: difference in ticks since the last frame, converted to seconds
	double deltaTime = (SDL_GetTicks() - _millisecsPreviousFrame) / 1000.0f;

	// Store "previous" frame time
	_millisecsPreviousFrame = SDL_GetTicks();

	// TODO: Update game objects...
	/*playerPosition.x += playerVelocity.x * deltaTime;
	playerPosition.y += playerVelocity.y * deltaTime;*/

	// Invoke all the systems that need to update
	registry->GetSystem<MovementSystem>().Update(deltaTime);

	// Update the registry to process the entities that are waiting to be created/deleted
	registry->Update();
}

void Game::Render() {
	SDL_SetRenderDrawColor(_renderer, 21, 21, 21, 255);
	SDL_RenderClear(_renderer); // clears the screen

	// Invoke all the systems that need to update
	registry->GetSystem<RenderSystem>().Update(_renderer);

	// TODO: Render all game objects...
	
	// Draw a rectangle
	/*SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
	SDL_Rect player = { 10, 10, 20, 20 };
	SDL_RenderFillRect(_renderer, &player);*/

	// Draw PNG texture
	
	// REMOVE
	////IMG_LoadTexture(_renderer, "assets/images/tank.png");
	//SDL_Surface* surface = IMG_Load("./assets/images/tank-tiger-right.png");
	//SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);
	//SDL_FreeSurface(surface); // free the surface up, because we don't need it anymore since we have the texture that we want to render
	//SDL_Rect dstRect = { 
	//	static_cast<int>(playerPosition.x), 
	//	static_cast<int>(playerPosition.y),
	//	32, 
	//	32 
	//};
	//SDL_RenderCopy(_renderer, texture, NULL, &dstRect); // render the texture to the screen
	//SDL_DestroyTexture(texture); // free the texture up, because we don't need it anymore since we have rendered it to the screen

	// TODO: Render game objects...

	SDL_RenderPresent(_renderer);  // paints window with the color set by SDL_SetRenderDrawColor by swapping the front buffer and back buffer (aka double-buffering)
}

void Game::Destroy() {
	// Destroy the renderer
	SDL_DestroyRenderer(_renderer);
	// Destroy the window
	SDL_DestroyWindow(_window);	
	// Quit SDL
	SDL_Quit();
}