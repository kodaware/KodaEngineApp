#pragma once

#include <glm/glm.hpp>
#include <SDL.h>

struct ProjectileEmitterComponent
{
	glm::vec2 projectileVelocity;
	int repeatInterval;
	int projectileDuration;
	int hitPercentDamage;
	bool isFriendly;
	int lastEmissionTime;

	ProjectileEmitterComponent(glm::vec2 projectileVelocity = glm::vec2(0), 
		int repeatInterval = 0, 
		int projectileDuration = 10000, 
		int hitPercentDamage = 10, 
		bool isFriendly = false)		
	{
		this->projectileVelocity = projectileVelocity;
		this->repeatInterval = repeatInterval;
		this->projectileDuration = projectileDuration;
		this->hitPercentDamage = hitPercentDamage;
		this->isFriendly = isFriendly;
		this->lastEmissionTime = SDL_GetTicks();
	}
};