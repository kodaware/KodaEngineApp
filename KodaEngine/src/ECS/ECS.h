#pragma once
#include "../Logger/Logger.h"
#include <bitset>
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <set>
#include <memory>
#include <deque>
#include <iostream>

const unsigned int MAX_COMPONENTS = 32;

//////////////////////////////////////////////////////////////////////////////////////////////////
// Signature
//////////////////////////////////////////////////////////////////////////////////////////////////
// We use a bitset (1s and 0s) to keep track of which components an entity has, and also helps
// keep track of which entities a system is interested in.
//////////////////////////////////////////////////////////////////////////////////////////////////
typedef std::bitset<MAX_COMPONENTS> Signature;

struct IComponent {
	protected:
		static int nextId;
};

// Used to assign a unique id to each component type
template <typename TComponent>
class Component: public IComponent {
	public:
		// Returns the unique it of Component<T>
		static int GetId() {
			static auto id = nextId++;
			return id;
		}
};

class Entity {
	private:
		int id;

	public:
		Entity(int id) : id(id) {};
		Entity(const Entity& entity) = default;
		void Kill();
		int GetId() const;

		// Manage entity tags and groups
		void Tag(const std::string& tag);
		bool HasTag(const std::string& tag) const;
		void Group(const std::string& group);
		bool BelongsToGroup(const std::string& group) const;

		// Operator overloading for entity objects
		Entity& operator =(const Entity& other) = default;
		bool operator ==(const Entity& other) const { return id == other.id; }
		bool operator !=(const Entity& other) const { return id != other.id; }
		bool operator >(const Entity& other) const { return id > other.id; }
		bool operator <(const Entity& other) const { return id < other.id; }

		// Manage entity components
		template<typename TComponent, typename ...TArgs> void AddComponent(TArgs&& ...args);
		template<typename TComponent> void RemoveComponent();
		template<typename TComponent> bool HasComponent() const;
		template<typename TComponent> TComponent& GetComponent() const;

		// Hold a pointer to the entity's owner registry
		class Registry* registry; // Forward Declaration of Registry class since it is used here but isn't defined until further down in the file.
};

//////////////////////////////////////////////////////////////////////////////////////////////////
// System
//////////////////////////////////////////////////////////////////////////////////////////////////
// The system processes entities that contain specific signature 
//////////////////////////////////////////////////////////////////////////////////////////////////
class System {
	private:
		Signature componentSignature;
		std::vector<Entity> entities;

	public:
		System() = default;
		~System() = default;

		void AddEntityToSystem(Entity entity);
		void RemoveEntityFromSystem(Entity entity);
		std::vector<Entity> GetSystemEntities() const;
		const Signature& GetComponentSignature() const;

		// Define the component type T that entites must have to be processed by this system
		template <typename TComponent> void RequireComponent();
};

//////////////////////////////////////////////////////////////////////////////////////////////////
// Pool
//////////////////////////////////////////////////////////////////////////////////////////////////
// A pool is just a vector (contiguous data) of objects of type T.
//////////////////////////////////////////////////////////////////////////////////////////////////
class IPool {
	public:
		virtual ~IPool() = default;
		virtual void RemoveEntityFromPool(int entityId) = 0;
};

template <typename T>
class Pool: public IPool {
	private:
		// Keep track of the vector of objects and the current number of elements
		std::vector<T> data;
		int size;

		// Helper maps to keep track of the entity ids per index, so the vector is always packed
		std::unordered_map<int, int> entityIdToIndex;
		std::unordered_map<int, int> indexToEntityId;

	public:
		Pool(int capacity = 100) { 
			size = 0;
			data.resize(capacity);
		}
		virtual ~Pool() = default;

		bool IsEmpty() const { 
			return size == 0; 
		}
		
		int GetSize() const { 
			return size; 
		}
		
		void Resize(int n) { 
			data.resize(n); 
		}
		
		void Clear() { 
			data.clear(); 
			size = 0;
		}
		
		void Add(T object) { 
			data.push_back(object); 
		}

		void Set(int entityId, T object) { 
			if (entityIdToIndex.find(entityId) != entityIdToIndex.end())
			{
				// If the element already exists, simply replace the component object
				int index = entityIdToIndex[entityId];
				data[index] = object;
			}
			else
			{
				// When adding a new object, we keep track of the entity ids and their vector index
				int index = size;
				entityIdToIndex.emplace(entityId, index);
				indexToEntityId.emplace(index, entityId);
				if (index >= data.capacity())
				{
					// If necessary, we resize by always doubling the current capacity
					data.resize(size * 2);
				}
				data[index] = object;
				size++;
			}
		}
		
		void Remove(int entityId) {
			// Copy the last element to the deleted position to keep the array packed
			int indexOfRemoved = entityIdToIndex[entityId];
			int indexOfLast = size - 1;
			data[indexOfRemoved] = data[indexOfLast];

			// Update the index-entity maps to point to the correct elements
			int entityIdOfLastElement = indexToEntityId[indexOfLast];
			entityIdToIndex[entityIdOfLastElement] = indexOfRemoved;
			indexToEntityId[indexOfRemoved] = entityIdOfLastElement;

			// Remove the last element from the array
			entityIdToIndex.erase(entityId);
			indexToEntityId.erase(indexOfLast);
			size--;
		}

		void RemoveEntityFromPool(int entityId) override {
			if (entityIdToIndex.find(entityId) != entityIdToIndex.end())
			{
				Remove(entityId);
			}
		}

		T& Get(int entityId) { 
			int index = entityIdToIndex[entityId];
			return static_cast<T&>(data[index]); 
		}

		T& operator [](unsigned int index) { return data[index]; }
		//bool operator >(const Entity& other) const { return id > other.GetId(); }
		//bool operator <(const Entity& other) const { return id < other.GetId(); }
};

//////////////////////////////////////////////////////////////////////////////////////////////////
// Registry
//////////////////////////////////////////////////////////////////////////////////////////////////
// The Registry manages the creation and destruction of entities, as well as adding systems and 
// adding components to entities.
//////////////////////////////////////////////////////////////////////////////////////////////////
class Registry {
	private:
		// Keep track of how many entities were added in the scene
		int numEntities = 0;
		// Temporary storage for entities that are to be added or killed during each Registry Update()
		std::set<Entity> entitiesToBeAdded;		// Entities awaiting creation in the next Registry Update()
		std::set<Entity> entitiesToBeKilled;	// Entities awaiting destruction in the next Registry Update()
		std::deque<int> freeIds;				// List of free entity IDs that were previously removed

		// Entity tags (one tag name per entity)
		std::unordered_map<std::string, Entity> entityPerTag;
		std::unordered_map<int, std::string> tagPerEntity;

		// Entity groups (a set of entities per group name)
		std::unordered_map<std::string, std::set<Entity>> entitiesPerGroup;
		std::unordered_map<int, std::string> groupPerEntity;

		// Vector of component pools.
		// Each pool contains all the data for a certain component type:
		// [Vector index = component type id]
		// [Pool index = entity id]
		std::vector<std::shared_ptr<IPool>> componentPools;

		// Vector of component signatures.
		// The signature lets us know which components are turned "on" for an entity.
		// [Vector index = entity id]
		std::vector<Signature> entityComponentSignatures;

		// Map of active systems (works like a Dictionary<key, value>).
		// An unordered map can be used since we don't care about the order of the systems.
		// [index = system type id]
		std::unordered_map<std::type_index, std::shared_ptr<System>> systems;

	public:
		Registry() = default;

		// Entity Management 
		void Update();
		Entity CreateEntity();		
		void KillEntity(Entity entity);		

		// Tag Management
		void TagEntity(Entity entity, const std::string& tag);
		bool EntityHasTag(Entity entity, const std::string& tag) const;
		Entity GetEntityByTag(const std::string& tag) const;
		void RemoveEntityTag(Entity entity);

		// Group Management
		void GroupEntity(Entity entity, const std::string& group);
		bool EntityBelongsToGroup(Entity entity, const std::string& group) const;
		std::vector<Entity> GetEntitiesByGroup(const std::string& group) const;
		void RemoveEntityGroup(Entity entity);

		// Component Management
		template <typename TComponent, typename ...TArgs> void AddComponent(Entity entity, TArgs&& ...args);
		template <typename TComponent> void RemoveComponent(Entity entity);
		template <typename TComponent> bool HasComponent(Entity entity) const;
		template <typename TComponent> TComponent& GetComponent(Entity entity) const;

		// System Management
		template <typename TSystem, typename ...TArgs> void AddSystem(TArgs&& ...args);
		template <typename TSystem> void RemoveSystem();
		template <typename TSystem> bool HasSystem() const;
		template <typename TSystem> TSystem& GetSystem() const;

		// Add and remove entities from systems:
		// Checks the component signature of a certain entity and add the entity to the systems
		// that are interested in that entity.		
		void AddEntityToSystems(Entity entity);
		void RemoveEntityFromSystems(Entity entity);
};

template <typename TComponent>
void System::RequireComponent() {
	const auto componentId = Component<TComponent>::GetId();
	componentSignature.set(componentId);
}

template <typename TSystem, typename ...TArgs> 
void Registry::AddSystem(TArgs&& ...args) {
	//TSystem* newSystem(new TSystem(std::forward<TArgs>(args)...)); // ORIG - replaced by smart pointer
	std::shared_ptr<TSystem> newSystem = std::make_shared<TSystem>(std::forward<TArgs>(args)...);
	// Add the system to the unordered systems map
	systems.insert(std::make_pair(std::type_index(typeid(TSystem)), newSystem));
}

template <typename TSystem> 
void Registry::RemoveSystem() {
	// Find the system type id in the systems unordered map and remove
	auto system = systems.find(std::type_index(typeid(TSystem)));
	systems.erase(system);
}

template <typename TSystem> 
bool Registry::HasSystem() const {
	// Check if the system type id is in the systems unordered map
	return systems.find(std::type_index(typeid(TSystem))) != systems.end();
}

template <typename TSystem> 
TSystem& Registry::GetSystem() const {
	// Find the system type id in the systems unordered map and return the system
	auto system = systems.find(std::type_index(typeid(TSystem)));
	//return *(static_cast<TSystem*>(system->second));
	return *(std::static_pointer_cast<TSystem>(system->second));
}

template <typename TComponent, typename ...TArgs>
void Registry::AddComponent(Entity entity, TArgs&& ...args) {
	// Get the actual Component and Entity IDs
	const auto componentId = Component<TComponent>::GetId();
	const auto entityId = entity.GetId();
	
	// Check if the component id we just got is greater than the current size of the componentPools, 
	// then resize the component pool(vector) to add one more
	if (componentId >= static_cast<int>(componentPools.size())) {
		componentPools.resize(componentId + 1, nullptr);
	}

	// If we still don't have a Pool for that component type, create new component pool for that type
	if (!componentPools[componentId]) {
		//Pool<TComponent>* newComponentPool = new Pool<TComponent>(); // ORIG - replaced by smart pointer
		std::shared_ptr<Pool<TComponent>> newComponentPool = std::make_shared<Pool<TComponent>>();
		componentPools[componentId] = newComponentPool;
	}

	// Get the pool of component values for that component type
	//Pool<TComponent>* componentPool = componentPools[componentId]; // ORIG - replaced by smart pointer
	std::shared_ptr<Pool<TComponent>> componentPool = std::static_pointer_cast<Pool<TComponent>>(componentPools[componentId]);

	// Create a new Component object of the type T, and forward the various parameters to the component constructor
	TComponent newComponent(std::forward<TArgs>(args)...);

	// Add the new component to the component pool list, using the entity id as the index
	componentPool->Set(entityId, newComponent);

	// Finally, change the component signature of the entity and set the component id on the bitset to 1 (on/true)
	entityComponentSignatures[entityId].set(componentId);

	Logger::Log("Component ID = " + std::to_string(componentId) + " was added to entity ID " + std::to_string(entityId));

	std::cout << "COMPONENT ID = " << componentId << " --> POOL SIZE: " << componentPool->GetSize() << std::endl;
}

template <typename TComponent>
void Registry::RemoveComponent(Entity entity) {
	const auto componentId = Component<TComponent>::GetId();
	const auto entityId = entity.GetId();	

	// Remove the component from the component list for that entity
	std::shared_ptr<Pool<TComponent>> componentPool = std::static_pointer_cast<Pool<TComponent>>(componentPools[componentId]);
	componentPool->Remove(entityId);

	// Set this component signature for that entity to false. Disable the bitset for the component id
	entityComponentSignatures[entityId].set(componentId, false);

	Logger::Log("Component ID = " + std::to_string(componentId) + " was removed from entity ID " + std::to_string(entityId));
}

template <typename TComponent>
bool Registry::HasComponent(Entity entity) const {
	const auto componentId = Component<TComponent>::GetId();
	const auto entityId = entity.GetId();
	// Check if the bitset for the component id is set to 1 (on/true)
	return entityComponentSignatures[entityId].test(componentId);
}

template <typename TComponent>
TComponent& Registry::GetComponent(Entity entity) const {
	const auto componentId = Component<TComponent>::GetId();
	const auto entityId = entity.GetId();
	auto componentPool = std::static_pointer_cast<Pool<TComponent>>(componentPools[componentId]);
	return componentPool->Get(entityId);
}

template <typename TComponent, typename ...TArgs>
void Entity::AddComponent(TArgs&& ...args) {
	registry->AddComponent<TComponent>(*this, std::forward<TArgs>(args)...);
}

template <typename TComponent>
void Entity::RemoveComponent() {
	registry->RemoveComponent<TComponent>(*this);
}

template <typename TComponent>
bool Entity::HasComponent() const {
	return registry->HasComponent<TComponent>(*this);
}

template <typename TComponent>
TComponent& Entity::GetComponent() const {
	return registry->GetComponent<TComponent>(*this);
}