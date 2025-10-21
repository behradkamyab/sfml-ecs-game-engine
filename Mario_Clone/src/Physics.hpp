#pragma once

#include "Components/CBoundingBox.hpp"
#include "Components/CTransform.hpp"
#include "Managers/ComponentManager.h"


namespace Physics
{


	inline bool is_collided(ComponentManager* component_manager, const size_t& id_a, const size_t& id_b)
	{
		auto a_transform = component_manager->get_component<CTransform>(id_a);
		auto a_bounding_box = component_manager->get_component<CBoundingBox>(id_a);
		auto b_transform = component_manager->get_component<CTransform>(id_b);
		auto b_bounding_box = component_manager->get_component<CBoundingBox>(id_b);


		auto a_position = a_transform->position;
		auto a_half_size = a_bounding_box->half_size;
		auto b_position = b_transform->position;
		auto b_half_size = b_bounding_box->half_size;

		// absolute distance between two points in each axis
		auto dx = std::abs(b_position.x - a_position.x);
		auto dy = std::abs(b_position.y - a_position.y);

		float intersect_x = dx - ( a_half_size.x + b_half_size.x );
		float intersect_y = dy - ( a_half_size.y + b_half_size.y );

		

		if (intersect_x < 0.0f && intersect_y < 0.0f)
		{

			// Collision detected
			return true;
		}

		
		// No collision
		return false;
		
	}



	inline sf::Vector2f get_overlap(ComponentManager* component_manager,const size_t& id_a, const size_t& id_b)
	{

		auto a_transform = component_manager->get_component<CTransform>(id_a);
		auto a_bounding_box = component_manager->get_component<CBoundingBox>(id_a);
		auto b_transform = component_manager->get_component<CTransform>(id_b);
		auto b_bounding_box = component_manager->get_component<CBoundingBox>(id_b);


		// Get the bounding boxes of the entities
		float x1 = a_transform->position.x;
		float x2 = b_transform->position.x;
		float half_w1 = a_bounding_box->half_size.x;
		float half_w2 = b_bounding_box->half_size.x;
		float y1 = a_transform->position.y;
		float y2 = b_transform->position.y;
		float half_h1 = a_bounding_box->half_size.y;
		float half_h2 = b_bounding_box->half_size.y;

		
		sf::Vector2f delta = { std::abs(x1 - x2), std::abs(y2 - y1) };
		float ox = (half_w1 + half_w2) - delta.x;
		float oy = (half_h1 + half_h2) - delta.y;
		sf::Vector2f overlap = { ox, oy };
		return overlap;
		


		//previous overlap.y > 0  --->> movement came from side they must be pushed in x direction
		// if the x <   from left and   x >     from right

		// previous overlap.x > 0 --->> movement came from top or bottom they must be pushed in y direction
		//a collision came from the top if it had a previous overlap,x > 0 and its y is higher (higher than what?)
		// a collision came from the bottom if it had a previous overlap,x > 0 and its y is lower (lower than what?)

		// previous no overlap
		// push all entities up
		//if the x value is greater than the y value then it collides with the side
		//if the y value is greater than the x value then it collides with the top or bottom
	}

	inline sf::Vector2f get_previous_overlap(ComponentManager* component_manager, const size_t& id_a, const size_t& id_b)
	{
		auto a_transform = component_manager->get_component<CTransform>(id_a);
		auto a_bounding_box = component_manager->get_component<CBoundingBox>(id_a);
		auto b_transform = component_manager->get_component<CTransform>(id_b);
		auto b_bounding_box = component_manager->get_component<CBoundingBox>(id_b);

		// 3. Get the bounding boxes of the entities
		float x1 = a_transform->prev_position.x;
		float x2 = b_transform->prev_position.x;
		float half_w1 = a_bounding_box->half_size.x;
		float half_w2 = b_bounding_box->half_size.x;
		float y1 = a_transform->prev_position.y;
		float y2 = b_transform->prev_position.y;
		float half_h1 = a_bounding_box->half_size.y;
		float half_h2 = b_bounding_box->half_size.y;


		sf::Vector2f delta = { std::abs(x1 - x2), std::abs(y2 - y1) };
		float ox = ( half_w1 + half_w2 ) - delta.x;
		float oy = ( half_h1 + half_h2 ) - delta.y;
		sf::Vector2f overlap = { ox, oy };
		return overlap;
		


	}
}
