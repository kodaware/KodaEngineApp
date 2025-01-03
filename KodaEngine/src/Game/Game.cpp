#include "Game.h"
#include "../Logger/Logger.h"
#include "../ECS/ECS.h"
#include "../Components/TransformComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/AnimationComponent.h"
#include "../Components/BoxColliderComponent.h"
#include "../Components/KeyboardControlledComponent.h"
#include "../Components/CameraFollowComponent.h"
#include "../Components/ProjectileEmitterComponent.h"
#include "../Components/HealthComponent.h"
#include "../Components/TextLabelComponent.h"
#include "../Systems/MovementSystem.h"
#include "../Systems/RenderSystem.h"
#include "../Systems/AnimationSystem.h"
#include "../Systems/CollisionSystem.h"
#include "../Systems/RenderColliderSystem.h"
#include "../Systems/DamageSystem.h"
#include "../Systems/ProjectileEmitSystem.h"
#include "../Systems/KeyboardControlSystem.h"
#include "../Systems/CameraMovementSystem.h"
#include "../Systems/ProjectileLifecycleSystem.h"
#include "../Systems/RenderTextSystem.h"
#include "../Systems/RenderHealthBarSystem.h"
#include "../Systems/RenderGUISystem.h"
#include <SDL.h>
#include <SDL_image.h>
#include <glm/glm.hpp>
#include <imgui/imgui.h>
#include <imgui/imgui_sdl.h>
#include <imgui/imgui_impl_sdl.h>	
#include <iostream>
#include <fstream>

int Game::_windowWidth;
int Game::_windowHeight;
int Game::mapWidth;
int Game::mapHeight;

Game::Game() {
	_isRunning = false;	
	_isDebug = false;
	registry = std::make_unique<Registry>(); // registry = new Registry(); - replaced with smart pointer
	assetManager = std::make_unique<AssetManager>(); 
	eventBus = std::make_unique<EventBus>();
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
	
	// Initialize SDL Fonts
	if (TTF_Init() != 0)
	{
		Logger::Err("Error initializing SDL TTF.");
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

	// Initialize the ImGui context
	ImGui::CreateContext();
	ImGuiSDL::Initialize(_renderer, _windowWidth, _windowHeight);

	// Initialize the camera view with the entire screen area
	camera.x = 0;
	camera.y = 0;
	camera.w = _windowWidth;
	camera.h = _windowHeight;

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
		// ImGui SDL input
		ImGui_ImplSDL2_ProcessEvent(&sdlEvent);
		ImGuiIO& io = ImGui::GetIO();
		int mouseX, mouseY;
		const int buttons = SDL_GetMouseState(&mouseX, &mouseY);
		io.MousePos = ImVec2(mouseX, mouseY);
		io.MouseDown[0] = buttons & SDL_BUTTON(SDL_BUTTON_LEFT);
		io.MouseDown[1] = buttons & SDL_BUTTON(SDL_BUTTON_RIGHT);

		// Handle core SDL events (close window, key pressed, etc...)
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
				// Debug mode				
				if (sdlEvent.key.keysym.sym == SDLK_d)
				{
					_isDebug = !_isDebug;
				}
				// Emit a KeyPressedEvent
				eventBus->EmitEvent<KeyPressedEvent>(sdlEvent.key.keysym.sym);
				break;
		}
	}; 

}

void Game::LoadLevel(int level) {
	// Add the systems that need to be processed in our game
	registry->AddSystem<MovementSystem>();
	registry->AddSystem<RenderSystem>();
	registry->AddSystem<AnimationSystem>();
	registry->AddSystem<CollisionSystem>();
	registry->AddSystem<RenderColliderSystem>();
	registry->AddSystem<DamageSystem>();
	registry->AddSystem<KeyboardControlSystem>();
	registry->AddSystem<CameraMovementSystem>();
	registry->AddSystem<ProjectileEmitSystem>();
	registry->AddSystem<ProjectileLifecycleSystem>();
	registry->AddSystem<RenderTextSystem>();
	registry->AddSystem<RenderHealthBarSystem>();
	registry->AddSystem<RenderGUISystem>();

	// Add assets to the asset store
	assetManager->AddTexture(_renderer, "tank-image", "./assets/images/tank-panther-right.png");
	assetManager->AddTexture(_renderer, "truck-image", "./assets/images/truck-ford-right.png");
	assetManager->AddTexture(_renderer, "tree-image", "./assets/images/tree.png");
	assetManager->AddTexture(_renderer, "heli-image", "./assets/images/chopper-spritesheet.png");
	assetManager->AddTexture(_renderer, "radar-image", "./assets/images/radar.png");
	assetManager->AddTexture(_renderer, "tilemap-image", "./assets/tilemaps/jungle.png");
	assetManager->AddTexture(_renderer, "bullet-image", "./assets/images/bullet.png");
	assetManager->AddFont("charriot-font", "./assets/fonts/charriot.ttf", 20);
	assetManager->AddFont("pico8-font-5", "./assets/fonts/pico8.ttf", 5);
	assetManager->AddFont("pico8-font-10", "./assets/fonts/pico8.ttf", 10);

	// Load the tilemap
	int tileSize = 32;
	double tileScale = 2.0;
	int mapNumCols = 25;
	int mapNumRows = 20;
	// Open the file
	std::fstream mapFile;
	mapFile.open("./assets/tilemaps/jungle.map");
	// Loop through the file rows and columns to create the tilemap
	// Goto the next row
	for (int y = 0; y < mapNumRows; y++)
	{
		// Goto the next column in the row
		for (int x = 0; x < mapNumCols; x++)
		{
			// move to the next character in the file
			char ch;
			mapFile.get(ch);
			// read the first digit of the character
			int srcRectY = std::atoi(&ch) * tileSize;
			mapFile.get(ch);
			// read the second digit of the character
			int srcRectX = std::atoi(&ch) * tileSize;
			// skips the comma between the two numbers
			mapFile.ignore(); 

			// For each tile read, create a new entity and add the necessary components
			Entity tile = registry->CreateEntity();
			tile.Group("tiles");
			tile.AddComponent<TransformComponent>(glm::vec2(x * tileScale * tileSize, y * tileScale * tileSize), glm::vec2(tileScale, tileScale), 0.0);
			tile.AddComponent<SpriteComponent>("tilemap-image", tileSize, tileSize, 0, false, srcRectX, srcRectY);
		}
	}
	mapFile.close();

	// Set the map width and height
	mapWidth = mapNumCols * tileSize * tileScale;
	mapHeight = mapNumRows * tileSize * tileScale;

	// Create entities and add components to them
	Entity heli = registry->CreateEntity();	
	heli.Tag("player");
	heli.AddComponent<TransformComponent>(glm::vec2(240.0, 110.0), glm::vec2(1.0, 1.0), 0.0);
	heli.AddComponent<RigidBodyComponent>(glm::vec2(0.0, 0.0));
	heli.AddComponent<SpriteComponent>("heli-image", 32, 32, 1);
	heli.AddComponent<AnimationComponent>(2, 10, true);
	heli.AddComponent<BoxColliderComponent>(32, 32);
	heli.AddComponent<KeyboardControlledComponent>(glm::vec2(0, -80), glm::vec2(80, 0), glm::vec2(0, 80), glm::vec2(-80, 0));
	heli.AddComponent<CameraFollowComponent>();
	heli.AddComponent<HealthComponent>(100);
	heli.AddComponent<ProjectileEmitterComponent>(glm::vec2(150.0, 150.0), 0, 10000, 10, true);

	Entity radar = registry->CreateEntity();
	radar.AddComponent<TransformComponent>(glm::vec2(_windowWidth - 74, 10.0), glm::vec2(1.0, 1.0), 0.0);
	radar.AddComponent<RigidBodyComponent>(glm::vec2(0.0, 0.0));
	radar.AddComponent<SpriteComponent>("radar-image", 64, 64, 2, true);
	radar.AddComponent<AnimationComponent>(8, 5, true);

	Entity tank = registry->CreateEntity();
	tank.Group("enemies");
	tank.AddComponent<TransformComponent>(glm::vec2(500.0, 500.0), glm::vec2(1.0, 1.0), 0.0);
	tank.AddComponent<RigidBodyComponent>(glm::vec2(20.0, 0.0));
	tank.AddComponent<SpriteComponent>("tank-image", 32, 32, 2);
	tank.AddComponent<BoxColliderComponent>(32, 32);
	//tank.AddComponent<ProjectileEmitterComponent>(glm::vec2(100.0, 0.0), 5000, 3000, 10, false);
	tank.AddComponent<HealthComponent>(100);

	Entity truck = registry->CreateEntity();
	truck.Group("enemies");
	truck.AddComponent<TransformComponent>(glm::vec2(120.0, 500.0), glm::vec2(1.0, 1.0), 0.0);
	truck.AddComponent<RigidBodyComponent>(glm::vec2(0.0, 0.0));
	truck.AddComponent<SpriteComponent>("truck-image", 32, 32, 1);
	truck.AddComponent<BoxColliderComponent>(32, 32);
	truck.AddComponent<ProjectileEmitterComponent>(glm::vec2(0.0, 100.0), 2000, 5000, 10, false);
	truck.AddComponent<HealthComponent>(100);

	Entity treeA = registry->CreateEntity();
	treeA.Group("obstacles");
	treeA.AddComponent<TransformComponent>(glm::vec2(600.0, 495.0), glm::vec2(1.0, 1.0), 0.0);	
	treeA.AddComponent<SpriteComponent>("tree-image", 16, 32, 2);
	treeA.AddComponent<BoxColliderComponent>(16, 32);

	Entity treeB = registry->CreateEntity();
	treeB.Group("obstacles");
	treeB.AddComponent<TransformComponent>(glm::vec2(400.0, 495.0), glm::vec2(1.0, 1.0), 0.0);	
	treeB.AddComponent<SpriteComponent>("tree-image", 16, 32, 2);
	treeB.AddComponent<BoxColliderComponent>(16, 32);

	Entity label = registry->CreateEntity();
	SDL_Color white = { 255, 255, 255, 255 };
	label.AddComponent<TextLabelComponent>(glm::vec2(_windowWidth / 2 - 40, 10), "TIGER HELI 2.0", "charriot-font", white, true);
}

void Game::Setup() {
	LoadLevel(1);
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

	// Reset all event handlers for the current frame
	eventBus->Reset();

	// Perform the subscription of the events for all systems
	registry->GetSystem<MovementSystem>().SubscribeToEvents(eventBus);
	registry->GetSystem<DamageSystem>().SubscribeToEvents(eventBus);
	registry->GetSystem<KeyboardControlSystem>().SubscribeToEvents(eventBus);
	registry->GetSystem<ProjectileEmitSystem>().SubscribeToEvents(eventBus);

	// Update the registry to process the entities that are waiting to be created/deleted
	registry->Update();

	// Invoke all the systems that need to update every frame
	registry->GetSystem<MovementSystem>().Update(deltaTime);
	registry->GetSystem<AnimationSystem>().Update();
	registry->GetSystem<CollisionSystem>().Update(eventBus);
	registry->GetSystem<ProjectileEmitSystem>().Update(registry);
	registry->GetSystem<CameraMovementSystem>().Update(camera);
	registry->GetSystem<ProjectileLifecycleSystem>().Update();
}

void Game::Render() {
	SDL_SetRenderDrawColor(_renderer, 21, 21, 21, 255);
	SDL_RenderClear(_renderer); // clears the screen

	// Invoke all the systems that need to update
	registry->GetSystem<RenderSystem>().Update(_renderer, assetManager, camera);
	registry->GetSystem<RenderTextSystem>().Update(_renderer, assetManager, camera);
	registry->GetSystem<RenderHealthBarSystem>().Update(_renderer, assetManager, camera);
	// If we are in Debug mode
	if (_isDebug)
	{
		registry->GetSystem<RenderColliderSystem>().Update(_renderer, camera);

		/*ImGui::NewFrame();
		ImGui::ShowDemoWindow();
		ImGui::Render();
		ImGuiSDL::Render(ImGui::GetDrawData());*/
		registry->GetSystem<RenderGUISystem>().Update(registry, camera);
	}

	// TODO: Render all game objects...
	
	// Draw a rectangle
	/*SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
	SDL_Rect player = { 10, 10, 20, 20 };
	SDL_RenderFillRect(_renderer, &player);*/

	SDL_RenderPresent(_renderer);  // paints window with the color set by SDL_SetRenderDrawColor by swapping the front buffer and back buffer (aka double-buffering)
}

void Game::Destroy() {
	ImGuiSDL::Deinitialize();
	ImGui::DestroyContext();
	// Destroy the renderer
	SDL_DestroyRenderer(_renderer);
	// Destroy the window
	SDL_DestroyWindow(_window);	
	// Quit SDL
	SDL_Quit();
}