#pragma once

#include "../ECS/ECS.h"
#include "../Components/TransformComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Events/CollisionEvent.h"
#include "../EventBus/EventBus.h"

class MovementSystem : public System
{
	public:
		MovementSystem() {
			// TODO: What are the entities that this system should be interested in?
			 RequireComponent<TransformComponent>();
			 RequireComponent<RigidBodyComponent>();
		};

		void SubscribeToEvents(const std::unique_ptr<EventBus>& eventBus) {
			eventBus->SubscribeToEvent<CollisionEvent>(this, &MovementSystem::OnCollision);
		}

		void OnCollision(CollisionEvent& event) {
			Entity a = event.a;
			Entity b = event.b;
			Logger::Log("The Damage system received an event collision between entities " + std::to_string(a.GetId()) + " and " + std::to_string(b.GetId()));

			if (a.BelongsToGroup("enemies") && b.BelongsToGroup("obstacles"))
			{
				OnEnemyHitsObstacle(a, b); // "a" is the enemy, "b" is the obstacle
			}
			if (a.BelongsToGroup("obstacles") && b.BelongsToGroup("enemies"))
			{
				OnEnemyHitsObstacle(b, a); // "a" is the enemy, "b" is the obstacle
			}
		};

		void OnEnemyHitsObstacle(Entity enemy, Entity obstacle) {
			// check if the enemy has a velocity (RigidBodyComponent)
			if (enemy.HasComponent<RigidBodyComponent>() && enemy.HasComponent<SpriteComponent>())
			{
				auto& rigidBody = enemy.GetComponent<RigidBodyComponent>();
				auto& sprite = enemy.GetComponent<SpriteComponent>();

				if (rigidBody.velocity.x != 0)
				{
					rigidBody.velocity.x *= -1; // flips the magnitude of the sprite velocity
					sprite.flip = (sprite.flip == SDL_FLIP_NONE) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE; // flips the sprite
				}
				if (rigidBody.velocity.y != 0)
				{
					rigidBody.velocity.y *= -1; // flips the magnitude of the sprite velocity
					sprite.flip = (sprite.flip == SDL_FLIP_NONE) ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE; // flips the sprite
				}
			}

			//auto& transform = enemy.GetComponent<TransformComponent>();
			//
			//// Reverse the direction of the enemy
			//rigidBody.velocity.x = -rigidBody.velocity.x;
			//rigidBody.velocity.y = -rigidBody.velocity.y;
		};

		void Update(double deltaTime) {
			// Loop through all the entities that this system is interested in
			for (auto entity : GetSystemEntities()) {
				 // TODO: Update entity position based on its velocity every frame of the game loop
				auto& transform = entity.GetComponent<TransformComponent>();
				const auto rigidBody = entity.GetComponent<RigidBodyComponent>();

				transform.position.x += rigidBody.velocity.x * deltaTime;
				transform.position.y += rigidBody.velocity.y * deltaTime;
				
				// Prevent player from moving outside the map boundaries
				if (entity.HasTag("player"))
				{
					int paddingLeft = 10;
					int paddingTop = 10;
					int paddingRight = 50;
					int paddingBottom = 50;

					transform.position.x = transform.position.x < paddingLeft ? paddingLeft : transform.position.x;
					transform.position.x = transform.position.x > Game::mapWidth - paddingRight ? Game::mapWidth - paddingRight : transform.position.x;
					transform.position.y = transform.position.y < paddingTop ? paddingTop : transform.position.y;
					transform.position.y = transform.position.y > Game::mapHeight - paddingBottom ? Game::mapHeight - paddingBottom : transform.position.y;
				}

				// OUTDATED - Kill all entities that are outside the map boundaries
				/*bool isEntityOutsideMap = (
					transform.position.x < 0 || 
					transform.position.x > Game::mapWidth || 
					transform.position.y < 0 || 
					transform.position.y > Game::mapHeight
				);*/
				
				// Check if entity is outside the map boundaries (with a 100 pixels forgiving margin)
				int margin = 100;
				bool isEntityOutsideMap = (
					transform.position.x < -margin ||
					transform.position.x > Game::mapWidth + margin ||
					transform.position.y < -margin ||
					transform.position.y > Game::mapHeight + margin
					);
				// Kill all entities that move outside the map boundaries
				if (isEntityOutsideMap && !entity.HasTag("player"))
				{
					entity.Kill();
				}				
			}
		};
};