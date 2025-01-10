#pragma once

#include "../ECS/ECS.h"
#include "../AssetManager/AssetManager.h"
#include "../EventBus/EventBus.h"
#include <SDL.h>
#include <sol/sol.hpp>

const int FPS = 60;
const int MILLISECS_PER_FRAME = 1000 / FPS; // 1000 milliseconds / 60 frames per second = 16.6667 milliseconds per frame

class Game {
	private :
		bool			_isRunning;
		bool 			_isDebug;
		int				_millisecsPreviousFrame = 0;
		SDL_Window*		_window;
		SDL_Renderer*	_renderer;		
		SDL_Rect		camera;

		sol::state lua;

		//Registry* registry; // ORIG - replaced raw pointer with smart pointer		
		std::unique_ptr<Registry> registry;
		std::unique_ptr<AssetManager> assetManager;
		std::unique_ptr<EventBus> eventBus;

	public:
		Game();
		~Game();
		void Initialize();
		void Run();
		void Setup();
		void ProcessInput();
		void Update();
		void Render();
		void Destroy();

		static int _windowWidth;
		static int _windowHeight;
		static int mapWidth;
		static int mapHeight;
}; 