

#include <SFML/Graphics.hpp>

#include "GameEngine.h"
#include "Managers/AssetManager.h"
#include "Scenes/Scene.hpp"


int main()
{


	std::unique_ptr<GameEngine> game_engine = std::make_unique<GameEngine>("../Configs/WindowConfiguration.ini");

	game_engine->initialize("../Assets/Assets.txt");
	game_engine->run();

	
}




/*for (auto& tile : m_entity_manager_->get_entities("Tile"))
{
	// get the tile's core components
	auto tile_transform = m_component_manager_->get_component<CTransform>(tile->get_id());
	auto tile_bb = m_component_manager_->get_component<CBoundingBox>(tile->get_id());

	if (!tile_transform || !tile_bb)
	{
		continue;
	}

	// get the overlap area vector between player and current tile
	auto current_overlap = Physics::get_overlap(m_component_manager_.get(), player_entity, tile);

	// if there is overlap in current frame
	if (current_overlap.x > 0 && current_overlap.y > 0)
	{
		// get the previous frame overlap
		auto previous_overlap = Physics::get_previous_overlap(m_component_manager_.get(), player_entity, tile);

		bool resolved = false;													// Flag to indicate if we resolved this collision yet

		// if there is a previous Y overlap resolve on x
		if (previous_overlap.y > 0)
		{
			// Resolve on X axis using current_overlap.x amount
			// Now, use prev_position.x to determine DIRECTION (Left vs Right push)
			if (( player_transform->prev_position.x + player_bb->half_size.x ) <= ( tile_transform->prev_position.x - tile_bb->half_size.x ))
			{
				// Player's previous right was left of or at tile's previous left -> Hit Right side of Tile
				player_transform->position.x -= current_overlap.x;				// Move player left
			}
			else // Player's previous left was right of or at tile's previous right -> Hit Left side of Tile
			{
				player_transform->position.x += current_overlap.x;				 // Move player right
			}
			player_transform->speed.x = 0;										 // Stop horizontal speed after resolving horizontally
			resolved = true;													 // Mark as resolved
		}
		//Else if there was previous X overlap, resolve on Y
		else if (previous_overlap.x > 0)
		{
			// Resolve on Y axis using current_overlap.y amount
			// Now, use prev_position.y to determine DIRECTION (Up vs Down push)
			if (( player_transform->prev_position.y + player_bb->half_size.y ) <= ( tile_transform->prev_position.y - tile_bb->half_size.y ))
			{
				// Player's previous bottom was above or at tile's previous top -> Hit Top of Tile (Landing)
				player_transform->position.y -= current_overlap.y;				 // Move player up
				m_player_config_.IS_GROUNDED = true;							 // Set grounded upon landing
			}
			else // Player's previous top was below or at tile's previous bottom -> Hit Bottom of Tile (Ceiling)
			{
				player_transform->position.y += current_overlap.y;				// Move player down
			}
			player_transform->speed.y = 0;										// Stop vertical speed after resolving vertically
			resolved = true;													// Mark as resolved
		}

		// --- Handling the common case: No overlap in the previous frame ---
		// In this {0, 0} prev_overlap case, the standard MTV approach is typically used.

		if (!resolved)
		{
			if (current_overlap.y <= current_overlap.x) // Vertical is min current overlap
			{
				// Resolve Y using current_overlap.y
				if (( player_transform->prev_position.y + player_bb->half_size.y ) <= ( tile_transform->prev_position.y - tile_bb->half_size.y ))
				{
					// Hit Top (Landing)
					player_transform->position.y -= current_overlap.y;
					player_transform->speed.y = 0;
					m_player_config_.IS_GROUNDED = true;
				}
				else
				{
					// Hit Bottom (Ceiling)
					player_transform->position.y += current_overlap.y;
					player_transform->speed.y = 0;
				}

			}
			else  // Horizontal is min current overlap (current_overlap.x < current_overlap.y)
			{
				// Resolve X using current_overlap.x
				if (( player_transform->prev_position.x + player_bb->half_size.x ) <= ( tile_transform->prev_position.x - tile_bb->half_size.x ))
				{
					// Hit Right side
					player_transform->position.x -= current_overlap.x;
					player_transform->speed.x = 0;
				}
				else
				{
					// Hit Left side
					player_transform->position.x += current_overlap.x;
					player_transform->speed.x = 0;
				}
			}
		}
	}

}
*/
