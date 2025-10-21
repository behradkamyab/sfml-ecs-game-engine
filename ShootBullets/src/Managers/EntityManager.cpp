#include"EntityManager.h"

#include <ranges>


// Todo add has_entity()



void EntityManager::remove_dead_entities(std::vector<std::shared_ptr<Entity>>& entities)
{

	std::erase_if(entities,
				  [](const std::shared_ptr<Entity>& e) { return !e->is_active(); });
}





void EntityManager::update()
{
	

	for (auto& entity: m_entities_to_add_)
	{

		m_entities_.push_back(entity);
		
		m_tagged_entities_[entity->get_tag()].push_back(entity);
		m_total_entities_++;
	}
	m_entities_to_add_.clear();

	remove_dead_entities(m_entities_);



	// remove dead entities from each vector of map

	for (auto& entities : m_tagged_entities_ | std::views::values)
	{
		remove_dead_entities(entities);
	}






	
	m_entities_to_remove_.clear();

}





/**
 * @brief Adds a new entity to the entity manager with the specified tag.
 *
 * This function creates a new entity with a unique ID and the provided tag. The entity is buffered for later integration
 * into the system, ensuring that it is added in a controlled manner (e.g., during the next update cycle).
 *
 * @param tag A string representing the tag or category of the entity (e.g., "player", "enemy", "obstacle").
 *
 * @return std::shared_ptr<Entity>& A reference to a shared pointer to the newly created entity.
 *
 * @note The entity is not immediately added to the active entity list. Instead, it is buffered in `m_entities_to_add_`
 *       for deferred processing. This allows for safe integration during the next update cycle.
 *
 * @warning ensure that the tag is unique or meaningful for your use case, as it may be used for entity lookup or categorization.
 */


std::shared_ptr<Entity>& EntityManager::add_entity(const std::string& tag)
{

	

	size_t entity_id = m_next_id_++;

	auto entity = std::make_shared<Entity>(entity_id, tag); // create the entity

	m_entities_to_add_.push_back(entity); // buffer the new entity for later integration

	return entity;


}





bool EntityManager::remove_entity(const size_t entity_id)
{
	/*
		@return bool

		if the given entity id is available in the active entities in the map, and also it is active (TRUE)
		- set the entity inactive in active entities map
		- add the entity id to the remove vector so it will be deleted in the next frame
		- return true

	 return false if the entity id is not founded or is inactive

	*/

		m_entities_to_remove_.emplace_back(entity_id);
		return true;


}



/**
 * @brief Retrieves all entities managed by the EntityManager.
 *
 * This function returns a reference to the vector containing all active entities in the system. The entities are stored
 * as shared pointers, ensuring their lifetimes are managed automatically.
 *
 * @return const std::vector<std::shared_ptr<Entity>>& A reference to the vector of all entities.
 *
 * @note The returned vector is a reference to the internal data structure. Modifying it directly may lead to undefined behavior.
 *
 * @warning Ensure that the vector is not modified outside the EntityManager, as it may break the consistency of the system.
 */

 std::vector<std::shared_ptr<Entity>>& EntityManager::get_entities()
{
	
	return m_entities_;
}



/**
 * @brief Retrieves all entities associated with a specific tag.
 *
 * This function returns a reference to the vector of entities that have the specified tag. If no entities are found with
 * the given tag, an empty vector is created and returned.
 *
 * @param tag A string representing the tag used to filter entities (e.g., "player", "enemy", "obstacle").
 *
 * @return const std::vector<std::shared_ptr<Entity>>& A reference to the vector of entities with the specified tag.
 *
 * @note If the tag does not exist in the `m_tagged_entities_` map, an empty vector is created and associated with the tag.
 *
 * @warning Ensure that the tag is valid and meaningful for your use case. Modifying the returned vector directly may lead to undefined behavior.
 */

const std::vector<std::shared_ptr<Entity>>& EntityManager::get_entities(const std::string& tag)
{

	if (!m_tagged_entities_.contains(tag)) { m_tagged_entities_[tag] = std::vector<std::shared_ptr<Entity>>(); }
	return m_tagged_entities_.at(tag);
}



/**
 * @brief Retrieves the entire map of tagged entities.
 *
 * This function returns a reference to the internal map that associates tags with vectors of entities. Each key in the map
 * is a tag, and the corresponding value is a vector of entities that share that tag.
 *
 * @return const std::unordered_map<std::string, std::vector<std::shared_ptr<Entity>>>& A reference to the map of tagged entities.
 *
 * @note The returned map is a reference to the internal data structure. Modifying it directly may lead to undefined behavior.
 *
 * @warning Ensure that the map is not modified outside the EntityManager, as it may break the consistency of the system.
 */

const std::unordered_map<std::string, std::vector<std::shared_ptr<Entity>>>& EntityManager::get_tagged_entities()
{
	return m_tagged_entities_;
}
