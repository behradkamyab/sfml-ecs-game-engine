#include"ComponentManager.h"

/**
	 * @brief Processes all buffered component additions.
	 *
	 * This function iterates through the components in the `m_components_to_add_` buffer and adds them to the appropriate data structures:
	 * - Adds the component to the entity's component list in `m_entity_components_`.
	 * - Adds the component to the type-specific component list in `m_component_type_entities_`.
	 * - Maps the component to its owning entity in `m_component_to_entity_`.
	 *
	 * After processing all buffered components, the buffer is cleared.
	 *
	 * @return void
	 *
	 * @note This function is typically called at the beginning of each frame to process deferred component additions.
	 *
	 * @warning Ensure that `m_components_to_add_` contains valid `(entity_id, component)` pairs. Invalid entries may lead to undefined behavior.
	
*/

void ComponentManager::apply_add()
{

	for (const auto& [entity_id , component] : m_components_to_add_)
	{
		// Add the component to the entity's component vector
		m_entity_components_[entity_id].push_back(component);

		// Add the component to the map of components of its type
		m_component_type_entities_[typeid( *component )].push_back(component);

		// Add the component's pointer to the entity-component map
		m_component_to_entity_[component.get()] = entity_id;
	}
	m_components_to_add_.clear();
}



/**
 * @brief Processes all buffered component removals.
 *
 * This function iterates through the components in the `m_components_to_remove_` buffer and removes them from the appropriate data structures:
 * - Removes the component from the entity's component list in `m_entity_components_`.
 * - Removes the component from the type-specific component list in `m_component_type_entities_`.
 * - Removes the component's pointer from the entity-component map in `m_component_to_entity_`.
 *
 * After processing all buffered removals, the buffer is cleared.
 *
 * @return void
 *
 * @note This function is typically called at the beginning of each frame to process deferred component removals.
 *
 * @warning Ensure that `m_components_to_remove_` contains valid `(entity_id, type)` pairs. Invalid entries may lead to undefined behavior.
 */


void ComponentManager::apply_remove()
{

	// iterate through the buffered removals
	for (auto& [entity_id, type] : m_components_to_remove_)
	{
		// Check if the entity exists in m_entity_components_
		if (auto it = m_entity_components_.find(entity_id); it != m_entity_components_.end())
		{
			auto& components = it->second;

			// Remove components of the specified type
			std::erase_if(components, [&type](const std::shared_ptr<Component>& component)
						  {
							  return std::type_index(typeid( *component )) == type;
						  });

			// Remove entity if it has no more components
			if (components.empty())
			{
				m_entity_components_.erase(it);
			}
		}


		// Remove from m_component_type_entities_
		if (auto it = m_component_type_entities_.find(type); it != m_component_type_entities_.end())
		{
			auto& type_components = it->second;
			std::erase_if(type_components, [entity_id, this](const std::shared_ptr<Component>& component)
						  {

				// the reason why we check this predicate with this map is because in the map of component types and the vector of shared ones
				// there is no connection between component and the entity so we must use this map to get track of which component belong to the entity
							  return m_component_to_entity_[component.get()] == entity_id;
						  });

			// Remove the type entry if it has no more associated entities
			if (type_components.empty())
			{
				m_component_type_entities_.erase(it);
			}
		}

			// remove the component from the component-to-entity map
			std::erase_if(m_component_to_entity_, [entity_id, &type](const auto& pair)
						  {
							  return pair.second == entity_id && typeid( *pair.first ) == type;
						  });
		
	}
m_components_to_remove_.clear();
}


/**
 * @brief Processes all buffered entity removals, removing all components associated with the specified entities.
 *
 * This function iterates through the entities in the `m_entities_to_remove_all_components_` buffer and removes all their components from the appropriate data structures:
 * - Removes the components from the entity's component list in `m_entity_components_`.
 * - Removes the components from the type-specific component list in `m_component_type_entities_`.
 * - Removes the components' pointers from the entity-component map in `m_component_to_entity_`.
 *
 * After processing all buffered entity removals, the buffer is cleared.
 *
 * @return void
 *
 * @note This function is typically called at the beginning of each frame to process deferred entity removals.
 *
 * @warning Ensure that `m_entities_to_remove_all_components_` contains valid entity IDs. Invalid entries may lead to undefined behavior.
 */



void ComponentManager::apply_remove_all()
{
	// iterate through the entity ids to remove all of their components
	for (auto entity_id : m_entities_to_remove_all_components_)
	{
		auto entity_it = m_entity_components_.find(entity_id);
		if (entity_it != m_entity_components_.end())
		{
			auto& components = entity_it->second;

			// Remove components from the type map and component-to-entity map
			for (auto& component : components)
			{
				std::type_index type = typeid(*component);
				
				// Remove from the type-based component map
				auto type_it = m_component_type_entities_.find(type);
				if (type_it != m_component_type_entities_.end())
				{
					auto& type_components = type_it->second;
					std::erase(type_components, component);

					// If no more components of this type, remove the type entry
					if (type_components.empty())
					{
						m_component_type_entities_.erase(type_it);
					}
				}

				// Remove the component from the entity-to-component map
				m_component_to_entity_.erase(component.get());
			}

			// Remove the entity's component list
			m_entity_components_.erase(entity_it);
		}
	}

	// Clear the list of entities that were marked for removal
	m_entities_to_remove_all_components_.clear();
		
}

ComponentManager::ComponentManager()
{
}

void ComponentManager::update()
{
	apply_add();
	apply_remove();
	apply_remove_all();
}








void ComponentManager::remove_all_components(size_t entity_id)
{

	m_entities_to_remove_all_components_.push_back(entity_id);
}

/**
 * @brief Retrieves all components associated with the specified entity.
 *
 * This function returns a reference to the vector of components for the given entity (`entity_id`).
 * If the entity does not exist or has no components, the returned vector will be empty.
 *
 * @param entity_id The ID of the entity whose components are being retrieved.
 *
 * @return std::vector<std::shared_ptr<Component>>& A reference to the vector of components for the entity.
 *
 * @note The returned vector is a reference to the internal data structure. Modifying it directly may lead to undefined behavior.
 *
 * @warning Ensure that the entity exists in `m_entity_components_` before calling this function.
 */


std::vector<std::shared_ptr<Component>>& ComponentManager::get_all_components(size_t entity_id)
{
	/*
		@return td::vector<std::shared_ptr<Component>>&
		get all the components for an entity

	*/
	if (m_entity_components_.contains(entity_id))
	{
		return m_entity_components_.at(entity_id);
	}
	

}

