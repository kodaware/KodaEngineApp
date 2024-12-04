#pragma once

#include "../ECS/ECS.h"
#include "../Components/ProjectileComponent.h"

class ProjectileLifecycleSystem : public System
{
	public:
		ProjectileLifecycleSystem() {
			RequireComponent<ProjectileComponent>();
		}

		void Update() {
			for (auto entity : GetSystemEntities())
			{
				// Kill projectiles after they reach their duration limit
				auto& projectile = entity.GetComponent<ProjectileComponent>();
				if (SDL_GetTicks() - projectile.startTime > projectile.duration)
				{
					entity.Kill();
				}
			}
		}
};
