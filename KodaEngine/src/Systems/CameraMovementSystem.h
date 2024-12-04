#pragma once

#include "../ECS/ECS.h"
#include "../Components/CameraFollowComponent.h"
#include "../Components/TransformComponent.h"
#include <SDL.h>

class CameraMovementSystem: public System {
	public:
		CameraMovementSystem() {
			RequireComponent<CameraFollowComponent>();
			RequireComponent<TransformComponent>();
		}

		void Update(SDL_Rect& camera) {
			for (auto entity: GetSystemEntities())
			{
				auto transform = entity.GetComponent<TransformComponent>();

				// Update the camera position to follow the entity		
				if (transform.position.x + (camera.w / 2) < Game::mapWidth)
				{
					camera.x = transform.position.x - (Game::_windowWidth / 2);
				}
				if (transform.position.y + (camera.h / 2) < Game::mapHeight)
				{
					camera.y = transform.position.y - (Game::_windowHeight / 2);
				}

				// Keep the camera rectangle view inside the screen limits
				camera.x = camera.x < 0 ? 0 : camera.x;
				camera.y = camera.y < 0 ? 0 : camera.y;
				// Don't go beyong the camera width and height
				camera.x = camera.x > camera.w ? camera.w : camera.x;
				camera.y = camera.y > camera.h ? camera.h : camera.y;
			}
		}
};