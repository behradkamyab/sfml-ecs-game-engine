#pragma once

#include <iostream>
#include <memory>
#include <typeindex>
#include<unordered_map>



#include"../Components/Component.hpp"



//Todo do we need to make the get functions const or not

class Component;

/**
 * @brief Manages components and their associations with entities in an Entity-Component-System (ECS) architecture.
 *
 * The `ComponentManager` class is responsible for:
 * - Adding, removing, and querying components for entities.
 * - Maintaining data structures to efficiently store and retrieve components.
 * - Buffering component additions and removals for deferred processing.
 *
 * This class is a core part of the ECS architecture and ensures that components are managed consistently and efficiently.
 */

class ComponentManager
{
private:

	// map from entity ids to its vector of components
	std::unordered_map<size_t, std::vector<std::shared_ptr<Component>>>				m_entity_components_;

	// map from components type to its all the entities that has this type
	std::unordered_map<std::type_index, std::vector<std::shared_ptr<Component>>>	m_component_type_entities_;



	// map from Component* to entity id
	std::unordered_map<Component*, size_t>											m_component_to_entity_;

	// add all the components in the next frame
	std::vector<std::pair<size_t, std::shared_ptr<Component>>>						m_components_to_add_;

	// remove  components in the next frame
	std::vector<std::pair<size_t, std::type_index>>									m_components_to_remove_;

	// if we want to remove all the components of specific entity
	std::vector<size_t>															    m_entities_to_remove_all_components_; 



	void apply_add();
	void apply_remove();
	void apply_remove_all();


public:
	ComponentManager();
	~ComponentManager()= default;


	// update the components
	void update();




	// Todo add Has function

	/**
		 * @brief Adds a component of type T to the specified entity.
		 *
		 * This function adds a component of the specified type to the entity with the given ID. If a component of the same type
		 * already exists for the entity, the function returns the existing component. Otherwise, it creates a new component,
		 * buffers it for later addition, and returns it.
		 *
		 * @tparam T The type of the component to add. Must inherit from `Component`.
		 * @tparam Args Variadic template parameter pack for the component's constructor arguments.
		 *
		 * @param entity_id The ID of the entity to which the component will be added.
		 * @param args Arguments to forward to the constructor of the component.
		 *
		 * @return std::shared_ptr<Component> A shared pointer to the component. If a component of type T already exists for
		 *         the entity, returns the existing component. Otherwise, creates a new component, buffers it for later addition,
		 *         and returns it.
		 *
		 * @throws None (but consider adding error handling for invalid entity IDs or other edge cases).
		 *
		 * @note This function buffers the component for later addition. The component will be officially added to the entity
		 *       when the `update` method of the ComponentManager is called.
		 *
		 * @warning Ensure that `T` inherits from `Component`. A static assertion enforces this requirement.
		 *
		 
		*/
	template<typename T,typename... Args>
	std::shared_ptr<Component> add_component(size_t entity_id , Args&&... args)
	{
		static_assert( std::is_base_of_v<Component, T>, "T must inherit from Component" ); // check for typename


		// first check if the entity id is in the entities_component map
		if (m_entity_components_.contains(entity_id))
		{
			auto components = m_entity_components_[entity_id]; // get all components for the entity

			for (const auto& component : components) //iterate through the components
			{
				// if the component is of type T, return the existing component
				if (auto ptr = std::dynamic_pointer_cast< T >( component ))
				{
					return ptr; // return the component if it matches the type
				}
			}
			
		}


		//  check if the entity exists in the buffered components
		for (const auto& [buffer_entity_id, buffer_component] : m_components_to_add_)
		{
			if (buffer_entity_id == entity_id)
			{
				if (auto ptr = std::dynamic_pointer_cast< T >( buffer_component ))
				{
					return ptr; //return the existing component from the buffer
				}
			}
		}

		//if the component doesn't exist, create a new one
		auto component = std::make_shared<T>(std::forward<Args>(args)...);

		// buffer the component for later execution
		m_components_to_add_.emplace_back(entity_id, component);

		return component;
	}





	/**
	@return void
	add the specific type of component and the entity id as a pair into the buffered to be removed in the next frame

	*/
	template<typename T>
	void remove_component(size_t entity_id)
	{
	

		m_components_to_remove_.emplace_back(entity_id, typeid( T ));
	}




	//remove all the components for an entity
	void remove_all_components(size_t entity_id);






	/**
		 * @brief Retrieves a specific component of type T for the specified entity.
		 *
		 * This function searches for a component of the specified type (`T`) associated with the given entity (`entity_id`).
		 * If the component is found, it returns a shared pointer to the component. If the component is not found, it returns `nullptr`.
		 *
		 * @tparam T The type of the component to retrieve. Must inherit from `Component`.
		 *
		 * @param entity_id The ID of the entity whose component is being retrieved.
		 *
		 * @return std::shared_ptr<T> A shared pointer to the component if found, otherwise `nullptr`.
		 *
		 * @note This function performs a linear search through the entity's component list. For better performance, consider caching frequently accessed components.
		 *
		 * @warning Ensure that `T` inherits from `Component`. A static assertion enforces this requirement.
		 */
	template <typename T>
	T* get_component(size_t entity_id)
	{

		/*
			@return reference to the specific component
			get the specific component type for an entity

		*/
		static_assert( std::is_base_of_v<Component, T>, "T must inherit from Component" );

		

		if (m_entity_components_.contains(entity_id))
		{
			for (auto& component: m_entity_components_[entity_id])
			{
				if (auto ptr = std::dynamic_pointer_cast< T >( component ))
				{
					return ptr.get();
					
				}
			}
		}

		// Check pending additions
		for (auto& [eid, component] : m_components_to_add_)
		{
			if (eid == entity_id)
			{
				if (auto ptr = dynamic_cast< T* >( component.get() ))
				{
					return ptr;
				}
			}
		}
		return nullptr;
	}


	std::vector<std::shared_ptr<Component>>& get_all_components(size_t entity_id);






	/**
	 * @brief Retrieves all components of a specific type across all entities.
	 *
	 * This function searches for all components of the specified type (`T`) in the `m_component_type_entities_` map.
	 * It returns a vector of raw pointers to the components of the specified type.
	 *
	 * @tparam T The type of the component to retrieve. Must inherit from `Component`.
	 *
	 * @return std::vector<T*> A vector of raw pointers to the components of the specified type.
	 *
	 * @note This function performs a lookup in the type-specific component map, making it efficient for retrieving components of a specific type.
	 *
	 * @warning Ensure that `T` inherits from `Component`. A static assertion enforces this requirement.
	 */
	template <typename T>
	std::vector<T*> get_all_components_of_type()
	{
		static_assert( std::is_base_of_v<Component, T>, "T must inherit from Component" );

		std::vector<T*> result;


		auto it = m_component_type_entities_.find(typeid( T ));
		if (it != m_component_type_entities_.end())
		{
			// Reserve space for performance
			result.reserve(it->second.size());

			for (const auto& component : it->second)
			{
				// Skip null components
				if (!component) continue;

				if (T* ptr = dynamic_cast< T* >( component.get() ))
				{
					result.push_back(ptr);
				}
			}
		}

		return result;
	}

};


