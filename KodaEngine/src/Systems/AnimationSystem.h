#pragma once

#include "../ECS/ECS.h"
#include "../Components/AnimationComponent.h"
#include "../Components/SpriteComponent.h"
#include <SDL.h>

class AnimationSystem: public System {
	public:
		AnimationSystem() {
			RequireComponent<AnimationComponent>();
			RequireComponent<SpriteComponent>();
		};

		void Update() {
			for (auto entity: GetSystemEntities())
			{
				auto& animation = entity.GetComponent<AnimationComponent>();
				auto& sprite = entity.GetComponent<SpriteComponent>();

				// Change the current frame
				animation.currentFrame = ((SDL_GetTicks() - animation.startTime) * animation.frameSpeedRate / 1000) % animation.numFrames;

				// Change the src rectangle of the sprite
				sprite.srcRect.x = animation.currentFrame * sprite.width;
			}
		}
};