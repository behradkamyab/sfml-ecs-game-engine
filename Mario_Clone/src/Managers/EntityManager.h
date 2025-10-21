#pragma once

#include <memory>
#include <vector>
#include <string>

#include"../Entity/Entity.hpp"

/// <Summary>
/// use the FACTORY design pattern
/// func => addEntity remove entity storage bookkeeping (its like logs)
///  we need to group entities together (store them by tags) it is usually tagged by string like Tile Player Bullet Enemy
///
///  Responsibilities => creating and destroying teh entities
///  Recycling Ids
///  track active/inactive
/// <Summary>
// the iterator invalidation can be possible if while u iterating over a collection and start modifying it (we must to delaying the effects)



class EntityManager
{
private:
	// tracks the next available id
	size_t											m_next_id_ = 1;

	// tracks the total number of entities (active + inactive)
	size_t											m_total_entities_ = 0;

	// store all the entities
	std::vector<std::shared_ptr<Entity>>			m_entities_; 

	// this because of iterator invalidation and we must add the entities if we want to create and in the next frame it will be added
	std::vector<std::shared_ptr<Entity>>			m_entities_to_add_;

	// vector of entities id which is going to be removed
	std::vector<size_t>						        m_entities_to_remove_; 

	// maps tag to a list of entity ids
	std::unordered_map<std::string, std::vector<std::shared_ptr<Entity>>>     m_tagged_entities_;




	void remove_dead_entities(std::vector<std::shared_ptr<Entity>>& entities);


public:
	EntityManager() = default;
	~EntityManager() = default;


	// this is useful when we want to add the entities inside the m_to_add vector to the main m_entities vector at the beginning of the frame
	void update(); 

	// add an entity to the m_entities_
	std::shared_ptr<Entity>& add_entity(const std::string& tag); 


	bool remove_entity(const size_t entity_id);
	std::vector<std::shared_ptr<Entity>>& get_entities();							  // get a reference to the m_entities_
	const std::vector<std::shared_ptr<Entity>>& get_entities(const std::string& tag); // return a reference to a tag entities
	const std::unordered_map<std::string, std::vector<std::shared_ptr<Entity>>>& get_tagged_entities();

};
