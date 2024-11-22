#pragma once

#include "../ECS/ECS.h"
#include "../EventBus/Event.h"
#include "../Components/BoxColliderComponent.h"
#include "../Components/TransformComponent.h"
#include "../Events/CollisionEvent.h"

class CollisionSystem : public System
{
public:
	CollisionSystem() {
		RequireComponent<TransformComponent>();
		RequireComponent<BoxColliderComponent>();
	};

	void Update(std::unique_ptr<EventBus>& eventBus) {		
		auto entities = GetSystemEntities();
		// Loop through all entities that the system is interested in
		for (auto i = entities.begin(); i != entities.end(); i++)
		{
			// get entity at the current position
			Entity a = *i;
			auto aTransform = a.GetComponent<TransformComponent>();
			auto aCollider = a.GetComponent<BoxColliderComponent>();

			// Loop all the entities that still need to be checked (to the right of i and not checked before)
			for (auto j = i; j != entities.end(); j++)
			{
				Entity b = *j;

				// Bypass if we are comparing the same entity
				if (a == b)
				{
					continue;
				}

				auto bTransform = b.GetComponent<TransformComponent>();
				auto bCollider = b.GetComponent<BoxColliderComponent>();

				// Perform the AABB collision check between entities a and b
				bool collisionHappened = CheckAABBCollision(
											aTransform.position.x + aCollider.offset.x, 
											aTransform.position.y + aCollider.offset.y, 
											aCollider.width, 
											aCollider.height, 
											bTransform.position.x + bCollider.offset.x, 
											bTransform.position.y + bCollider.offset.y, 
											bCollider.width, 
											bCollider.height);
				
				if (collisionHappened)
				{
					Logger::Log("Entity " + std::to_string(a.GetId()) + " is colliding with entity " + std::to_string(b.GetId()));

					// Create a collision event and send it to the event bus
					eventBus->EmitEvent<CollisionEvent>(a, b);
				}
			}
		}
	}

	bool CheckAABBCollision(double aX, double aY, double aW, double aH, double bX, double bY, double bW, double bH) {
		// Check for collision between a and b (AABB Collision Check)
		return (
			aX < bX + bW && 
			aX + aW > bX && 
			aY < bY + bH && 
			aY + aH > bY);
	}
};