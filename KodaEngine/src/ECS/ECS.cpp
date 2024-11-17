#include "ECS.h"
#include "../Logger/Logger.h"
#include <algorithm>

int IComponent::nextId = 0;

int Entity::GetId() const {
	return id;
}

void System::AddEntityToSystem(Entity entity) {
	entities.push_back(entity);
}

void Registry::AddEntityToSystems(Entity entity) {
	const auto entityId = entity.GetId();
	// Match entityComponentSignature <---> systemComponentSignature
	const auto& entityComponentSignature = entityComponentSignatures[entityId];
	// Loop through all systems in unordered map, get each system component signature and check if the entity component signature matches
	for (auto& system: systems)
	{
		const auto& systemComponentSignature = system.second->GetComponentSignature();
		// If the component signatures match, add the entity to the system list of entities
		bool isInterested = (entityComponentSignature & systemComponentSignature) == systemComponentSignature; // Perform a bitwise comparison between the entity and system component signatures
		if (isInterested)
		{
			system.second->AddEntityToSystem(entity);
		}
	}
}

void System::RemoveEntityFromSystem(Entity entity) {
	//entities.erase(std::remove(entities.begin(), entities.end(), entity), entities.end());
	entities.erase(std::remove_if(entities.begin(), entities.end(), [&entity](Entity other) {
		// ORIG: if the IDs match, erase the entity otherwise keep it
		//return entity.GetId() == other.GetId();
		
		// NEW: if the OBJECTs match, erase the entity otherwise keep it (uses operator overload declaration in header file)
		return entity == other;
	}), entities.end());
}

std::vector<Entity> System::GetSystemEntities() const {
	return entities;
}

const Signature& System::GetComponentSignature() const {
	return componentSignature;
}

Entity Registry::CreateEntity() {
	int entityId;

	entityId = numEntities++;

	Entity entity(entityId);
	entity.registry = this;
	entitiesToBeAdded.insert(entity);

	// Make sure the entityComponentSignatures vector can accomodate the new entity
	if (entityId >= entityComponentSignatures.size())
	{
		entityComponentSignatures.resize(entityId + 1);
	}

	Logger::Log("Entity created with ID: " + std::to_string(entityId));

	return entity;
}

void Registry::Update() {
	// TODO: Add the entities that are waiting to be created to the active Systems	
	// Add the entities that are waiting to be created to the active Systems
	for (auto entity: entitiesToBeAdded)
	{
		AddEntityToSystems(entity);
	}
	entitiesToBeAdded.clear();

	// TODO: Remove the entities that are waiting to be killed from the active Systems
}