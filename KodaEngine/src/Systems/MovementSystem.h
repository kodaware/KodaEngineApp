#pragma once

#include "../ECS/ECS.h"
#include "../Components/TransformComponent.h"
#include "../Components/RigidBodyComponent.h"

class MovementSystem : public System
{
	public:
		MovementSystem() {
			// TODO: What are the entities that this system should be interested in?
			 RequireComponent<TransformComponent>();
			 RequireComponent<RigidBodyComponent>();
		};

		void Update(double deltaTime) {
			// Loop through all the entities that this system is interested in
			for (auto entity : GetSystemEntities()) {
				 // TODO: Update entity position based on its velocity every frame of the game loop
				auto& transform = entity.GetComponent<TransformComponent>();
				const auto rigidBody = entity.GetComponent<RigidBodyComponent>();

				transform.position.x += rigidBody.velocity.x * deltaTime;
				transform.position.y += rigidBody.velocity.y * deltaTime;
			}
		};
};