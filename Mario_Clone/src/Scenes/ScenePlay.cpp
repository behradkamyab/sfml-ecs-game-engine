// ReSharper disable CppCStyleCast
// ReSharper disable CppMemberFunctionMayBeConst
#include "ScenePlay.h"

#include <fstream>

#include"../GameEngine.h"
#include"../Managers/ComponentManager.h"
#include "../Action.hpp"
#include "../Physics.hpp"
#include "../Components/CAnimation.hpp"
#include "../Components/CBoundingBox.hpp"
#include "../Components/CGravity.hpp"
#include "../Components/CTransform.hpp"
#include "../Components/CInput.hpp"
#include "../Components/CState.hpp"


class CState;

ScenePlay::ScenePlay(GameEngine* game_engine, const std::string& level_path):
	Scene(game_engine),
	m_level_path_(level_path)
{
	init(level_path);
}



void ScenePlay::init(const std::string& level_path)
{
	m_entity_manager_ = std::make_unique<EntityManager>();
	m_component_manager_ = std::make_unique<ComponentManager>();

	register_action( sf::Keyboard::Scan::P ,     Action::Name::PAUSE);
	register_action( sf::Keyboard::Scan::Escape, Action::Name::QUIT );
	register_action( sf::Keyboard::Scan::A,      Action::Name::LEFT );
	register_action( sf::Keyboard::Scan::W,      Action::Name::UP );
	register_action( sf::Keyboard::Scan::D,      Action::Name::RIGHT );
	register_action( sf::Keyboard::Scan::S,      Action::Name::DOWN );
	register_action( sf::Keyboard::Scan::E,      Action::Name::JUMP );
	register_action( sf::Keyboard::Scan::Space,  Action::Name::SHOOT );




	load_level(level_path);
	
}

void ScenePlay::load_level(const std::string& file_name)
{
	// reset the entity manager every time we load a level
	m_entity_manager_ = std::make_unique<EntityManager>();
	m_component_manager_ = std::make_unique<ComponentManager>();



	std::ifstream stream(file_name);
	std::string line;
	while (std::getline(stream, line))
	{
		std::istringstream iss(line);
		std::string type;

		std::string anim_name;
		iss >> type;
		if (type == "Background")
		{
			
			iss >> anim_name;
			create_background(anim_name);
		}
		else if (type == "TileGround")
		{
			float x, y;
			
			iss >> anim_name >> x >> y;
			//create_ground(x, y);
			
		}
		else if (type == "Tile")
		{
			
			float x, y;
			iss >> anim_name >> x >> y;
			create_tile(anim_name,x , y);
		}
		else if (type == "Chest")
		{

			float x, y;
			iss >> anim_name >> x >> y;
			create_chest(anim_name, x, y);
		}
		else if (type == "Dec")
		{
			float x, y;
			iss >> anim_name >> x >> y;
			create_dec(anim_name, x, y);
		}
		else if (type == "Player")
		{
			float x, y, cx, cy, speed, max_speed, jump, gravity;
			std::string weapon;
			iss >> x >> y >> cx >> cy >> speed >> max_speed >> jump >> gravity >> weapon;
			m_player_config_.X = x;
			m_player_config_.Y = y;
			m_player_config_.CX = cx;
			m_player_config_.CY = cy;
			m_player_config_.SPEED = speed;
			m_player_config_.MAXSPEED = max_speed;
			m_player_config_.JUMP = jump;
			m_player_config_.GRAVITY = gravity;
			m_player_config_.WEAPON = weapon;
		}

	}

	spawn_player();
	

}


sf::Vector2f ScenePlay::grid_to_mid_pixel(float x, float y, const sf::Vector2f& size, const sf::Vector2f& scale)
{
	// 1. Calculate the absolute pixel coordinates of the target grid cell's bottom-left corner.
	float grid_cell_bottom_left_x = x * m_grid_size_.x;
	// Add 1 to grid_y because grid coords are typically top-left,
	// but we want the bottom edge of that cell row.
	float grid_cell_bottom_left_y = ( y + 1.0f ) * m_grid_size_.y;

	// 2. Calculate the SCALED half-dimensions of the entity.
	//    This represents the distance from the center to the edges AFTER scaling.
	float scaled_half_width = ( size.x * scale.x ) / 2.0f;
	float scaled_half_height = ( size.y * scale.y ) / 2.0f;

	// 2. Calculate the required position for the sprite's CENTER (which is its origin)
	//    so that its bottom-left corner aligns with the grid cell's bottom-left corner.
	float target_center_x = grid_cell_bottom_left_x + scaled_half_width;
	float target_center_y = grid_cell_bottom_left_y - scaled_half_height;

	// This is the position you should set for the sprite using sprite.setPosition()
	return { target_center_x, target_center_y };


}

const std::shared_ptr<Entity>& ScenePlay::player()
{
	auto& player = m_entity_manager_->get_entities("Player");
	return player.front();
}

void ScenePlay::create_background(const std::string& anim_name)
{
	auto background = m_entity_manager_->add_entity("Background");
	auto anim = m_component_manager_->add_component<CAnimation>(background->get_id(), m_game_->get_assets()->get_animation(anim_name), true);
	auto window_size = (sf::Vector2f)m_game_->window()->getSize();

	auto size = m_component_manager_->get_component<CAnimation>(background->get_id())->animation->get_size();

	// Calculate the scale needed to make the image exactly fit the window dimensions
	float scale_x = ( size.x > 0 ) ? ( window_size.x / size.x ) : 1.0f;
	float scale_y = ( size.y > 0 ) ? ( window_size.y / size.y ) : 1.0f;
	sf::Vector2f scale_vec(scale_x, scale_y);

	// We want the top-left of the scaled image at (0,0) of the window.
	// Since the sprite's origin is set to its CENTER in CAnimation,
	// we need to position the CENTER at the center of the window.
	sf::Vector2f target_pos = { window_size.x / 2.0f, window_size.y / 2.0f };

	m_component_manager_->add_component<CTransform>(background->get_id(), target_pos, scale_vec);
}

void ScenePlay::create_ground(float x, float y)
{
	// create the tile entity
	auto tile = m_entity_manager_->add_entity("Tile");
	


	auto id = tile->get_id();

	std::cout << "Creating tile with ID: " << id << std::endl;
	sf::Vector2f target_pos = grid_to_mid_pixel(x, y, m_grid_size_, { 1.0f, 1.0f });
	sf::Vector2f scale = { 1.f,1.f };


	sf::Vector2f collision_size = m_grid_size_;
	std::cout << "Entity with this id: "<< id << "has " << "Collision size: " << collision_size.x << ", " << collision_size.y << std::endl;

	m_component_manager_->add_component<CTransform>(tile->get_id(), target_pos, scale);
	m_component_manager_->add_component<CBoundingBox>(tile->get_id(), collision_size);
}

void ScenePlay::create_tile(const std::string& anim_name, float x , float y)
{

	auto tile = m_entity_manager_->add_entity("Tile");
	auto anim = m_component_manager_->add_component<CAnimation>(tile->get_id(), m_game_->get_assets()->get_animation(anim_name) , true);
	auto id = tile->get_id();

	auto size = m_component_manager_->get_component<CAnimation>(tile->get_id())->animation->get_size();



	
	 float scale_x = ( size.x > 0 ) ? ( m_grid_size_.x / size.x ) : 1.0f;
	 float scale_y = ( size.y > 0 ) ? ( m_grid_size_.y / size.y ) : 1.0f;

	 sf::Vector2f scale_vec(scale_x, scale_y);
	 sf::Vector2f tile_bbox_size = m_grid_size_;
	 sf::Vector2f target_pos = grid_to_mid_pixel(x, y, size, scale_vec);

	
	
	 m_component_manager_->add_component<CTransform>(tile->get_id(), target_pos, scale_vec);
	 m_component_manager_->add_component<CBoundingBox>(tile->get_id(), tile_bbox_size);
}




void ScenePlay::create_chest(const std::string& anim_name, float x, float y)
{
	auto chest = m_entity_manager_->add_entity("Chest");
	auto anim = m_component_manager_->add_component<CAnimation>(chest->get_id(), m_game_->get_assets()->get_animation(anim_name), false , false);
	

	auto size = m_component_manager_->get_component<CAnimation>(chest->get_id())->animation->get_size();
	sf::Vector2f scale_vec(2.0f, 2.0f);
	sf::Vector2f target_pos = grid_to_mid_pixel(x, y, size, scale_vec);
	m_component_manager_->add_component<CTransform>(chest->get_id(), target_pos, scale_vec);


	// Use the original size for bounding box
	m_component_manager_->add_component<CBoundingBox>(chest->get_id(), size);
}


void ScenePlay::create_dec(const std::string& anim_name, float x, float y)
{
	// create the dec entity
	auto tile = m_entity_manager_->add_entity("Dec");

	// set the position of the dec sprite
	auto anim = m_component_manager_->add_component<CAnimation>(tile->get_id(), m_game_->get_assets()->get_animation(anim_name), true);

	m_entity_manager_->update();
	m_component_manager_->update();
	auto size = m_component_manager_->get_component<CAnimation>(tile->get_id())->animation->get_size();
	sf::Vector2f scale_vec(2.0f, 2.0f);

	

	sf::Vector2f target_pos = grid_to_mid_pixel(x, y, size, scale_vec);
	// set the transform position from grid to the actual pixel position
	m_component_manager_->add_component<CTransform>(tile->get_id(), target_pos, scale_vec);
	
	
}




void ScenePlay::spawn_player()
{

	auto player = m_entity_manager_->add_entity("Player");
	auto animation = m_component_manager_->add_component<CAnimation>(player->get_id(), m_game_->get_assets()->get_animation("Idle"), true);

	m_entity_manager_->update();
	m_component_manager_->update();

	auto anim_size = m_component_manager_->get_component<CAnimation>(player->get_id())->animation->get_size();
	sf::Vector2f scale_vec(2.0f, 2.0f);
	sf::Vector2f target_pos = grid_to_mid_pixel(m_player_config_.X,m_player_config_.Y, anim_size, scale_vec);

	sf::Vector2f player_bbox_size(m_player_config_.CX, m_player_config_.CY);


	sf::Vector2f player_render_scale(2.0f, 2.0f);

	m_component_manager_->add_component<CTransform>(player->get_id(),
													 target_pos,
													 player_render_scale);
	m_component_manager_->add_component<CBoundingBox>(player->get_id(), player_bbox_size);
	m_component_manager_->add_component<CInput>(player->get_id());
	m_component_manager_->add_component<CGravity>(player->get_id(),m_player_config_.GRAVITY);
	m_component_manager_->add_component<CState>(player->get_id());

	
	//Todo add the player weapon component
	// Todo be sure to destroy the dead player if you're respawing
}


void ScenePlay::spawn_bullets(std::shared_ptr<Entity> entity)
{
	auto player_transform = m_component_manager_->get_component<CTransform>(entity->get_id());
	auto player_bb = m_component_manager_->get_component<CBoundingBox>(entity->get_id());


	if (!player_transform)
	{
		std::cerr << "Cannot spawn bullet: Player entity missing CTransform component." << std::endl;
		return;
	}


	auto bullet = m_entity_manager_->add_entity("Bullet");





	float horizontal_direction = 0.f;
	sf::Vector2f bullet_bbox_size = m_game_->get_assets()->get_animation(m_player_config_.WEAPON)->get_size();
	sf::Vector2f initial_bullet_velocity = { 0.0f, 0.0f };
	sf::Vector2f bullet_scale = player_transform->scale;
	sf::Vector2f bullet_pos = player_transform->position;


	if (player_transform->scale.x > 0 )
	{
		horizontal_direction = 1.f;
		bullet_scale.x = 3.f;
	}
	else
	{
		horizontal_direction = -1.f;
		bullet_scale.x = -3.f;
	}


	bullet_scale.y = 3.f;
	initial_bullet_velocity.x = horizontal_direction * 650.f;
	initial_bullet_velocity.x = std::clamp(initial_bullet_velocity.x, -m_player_config_.MAXSPEED, m_player_config_.MAXSPEED);

	if (player_bb)
	{
		float spawn_offset_x = player_bb->half_size.x + bullet_bbox_size.x * 0.5f; // Offset by player half-width + half bullet width

		if (player_transform->scale.x < 0)
		{ // If facing left, offset to the left
			spawn_offset_x = -spawn_offset_x;
		}
		bullet_pos.x += spawn_offset_x;
	}

	auto anim = m_component_manager_->add_component<CAnimation>(bullet->get_id(), m_game_->get_assets()->get_animation(m_player_config_.WEAPON), true);
	auto bullet_transform = m_component_manager_->add_component<CTransform>(
		bullet->get_id(),
		bullet_pos,      // Set the calculated starting position
		bullet_scale,	// Set the calculated scale (inherits/adjusts player facing)
		initial_bullet_velocity,
		0.f
	);


	
	auto bounding_box = m_component_manager_->add_component<CBoundingBox>(bullet->get_id(), bullet_bbox_size);

	//Todo this should spawn a bullet at the given entity going in the direction of the player
}

void ScenePlay::draw_grid()
{
	
	// Constants
	constexpr int CELL_SIZE = 64;
	const sf::Color GRID_COLOR{ 255, 255, 255, 50 }; // Semi-transparent white
	const sf::Color TEXT_COLOR{ 0, 255, 0, 150 };    // Semi-transparent green

	// Get window dimensions
	auto window_size = m_game_->window()->getSize();
	int cols = ( window_size.x + CELL_SIZE - 1 ) / CELL_SIZE; // Round up
	int rows = ( window_size.y + CELL_SIZE - 1 ) / CELL_SIZE; // Round up

	// 1. Draw grid lines
	sf::VertexArray grid_lines(sf::PrimitiveType::Lines);

	// Vertical lines
	for (int x = 0; x <= cols * CELL_SIZE; x += CELL_SIZE)
	{
		grid_lines.append({ {static_cast< float >( x ), 0.f}, GRID_COLOR });
		grid_lines.append({ {static_cast< float >( x ), static_cast< float >( window_size.y )}, GRID_COLOR });
	}

	// Horizontal lines
	for (int y = 0; y <= rows * CELL_SIZE; y += CELL_SIZE)
	{
		grid_lines.append({ {0.f, static_cast< float >( y )}, GRID_COLOR });
		grid_lines.append({ {static_cast< float >( window_size.x ), static_cast< float >( y )}, GRID_COLOR });
	}
	m_game_->window()->draw(grid_lines);

	// 2. Draw coordinates (optimized)
	static sf::Font font; // Static to load only once
	if (!font.getInfo().family.empty() || font.openFromFile("C:/Windows/Fonts/Arial.ttf"))
	{
		sf::Text coord_text(font,"",12);
		coord_text.setFillColor(TEXT_COLOR);

		for (int y = 0; y < rows; ++y)
		{
			for (int x = 0; x < cols; ++x)
			{
				coord_text.setString("(" + std::to_string(x) + "," + std::to_string(y) + ")");
				coord_text.setPosition({ x * CELL_SIZE + 2.f, y * CELL_SIZE + 2.f });
				m_game_->window()->draw(coord_text);
			}
		}
	}
}


void ScenePlay::update(const float dt)
{
	m_frame_++;
	if (!m_paused_)
	{
		s_movement(dt);
		s_lifespan();
		s_collision();
		s_animation();	
	}
	m_entity_manager_->update();
	m_component_manager_->update();
	

}

void ScenePlay::s_animation()
{


	for (auto& entity : m_entity_manager_->get_entities())
	{
		auto animation = m_component_manager_->get_component<CAnimation>(entity->get_id());

		if (animation && animation->animation)
		{
			if (entity->get_tag() == "Player")
			{
				std::string current_animation_name = animation->animation->get_name();
				std::string desired_animation = "Idle";

				bool loop_enabled = true;

				auto state = m_component_manager_->get_component<CState>(entity->get_id());
				if (!state) continue; // Safety check


				// Determine desired animation based on player state
				if (state->state == "OnGround") // Check for the "On Ground" state first
				{
					if (std::abs(m_component_manager_->get_component<CTransform>(entity->get_id())->speed.x) > 0.1f)
					{
						desired_animation = "Run"; // Moving horizontally on ground
					}
					else
					{
						desired_animation = "Idle"; // Not moving horizontally on ground
					}
				}

				else if (state->state == "Jump")
				{
					/*auto new_animation = m_game_->get_assets()->get_animation("Jump");
					animation->set_animation(new_animation, true);*/
					desired_animation = "Jump";
					loop_enabled = false;					//jump animation plays ONCE
				}
				else if (state->state == "Run")
				{
					desired_animation = "Run";
					loop_enabled = true;
				}
				else if (state->state == "Falling")
				{
					
					desired_animation = "Idle";
					loop_enabled = true; // Idle loops

					
				}

				

				if (current_animation_name != desired_animation)
				{
					auto new_animation_asset = m_game_->get_assets()->get_animation(desired_animation);
					animation->set_animation(new_animation_asset, true, loop_enabled);
				}
			}


			if (!animation->is_playing)
			{
				continue;
			}

			animation->animation->update();						  // Update the animation



			//  Check if a "RepeatMode::Once" animation has finished
			if (animation->animation->get_repeat_mode() == Animation::RepeatMode::Once &&
				animation->animation->has_ended())
			{
				// Animation finished playing, so stop it for next frame
				animation->is_playing = false;

				
			}

		}
	}
	
}

void ScenePlay::s_movement(const float dt)
{
	s_player_movement(dt);
	s_bullet_movement(dt);

}

void ScenePlay::s_player_movement(const float dt)
{


	// get player components
	auto input = m_component_manager_->get_component<CInput>(player()->get_id());
	auto transform = m_component_manager_->get_component<CTransform>(player()->get_id());
	auto state = m_component_manager_->get_component<CState>(player()->get_id());
	auto gravity = m_component_manager_->get_component<CGravity>(player()->get_id());


	

	// basic checks if either of them is null
	if (!input || !transform || !gravity || !state) { return; }


	// for Collision detection
	transform->prev_position = transform->position;


	// ----------Shoot Logic----------

	if (input->shoot_cooldown_timer > 0 )
	{
		input->shoot_cooldown_timer -= dt;
		if (input->shoot_cooldown_timer < 0)
		{
			input->shoot_cooldown_timer = 0;						// Prevent negative time
		}
	}


	if (input->can_shoot)
	{
		input->can_shoot = false;

		//check if the player is ABLE to fire cooldown finished
		if (input->shoot_cooldown_timer <= 0)
		{
			spawn_bullets(player());

			// Reset the timer
			input->shoot_cooldown_timer = input->shoot_cooldown_duration;
		}
	}





	// ----- vertical movement -----
	// handle jump input (independent of horizontal)
	if (input->can_jump && state->state == "OnGround") 
	{
		
		transform->speed.y = m_player_config_.JUMP;					// Apply jump speed (negative value)
		state->state = "Jump";						                // Player is no longer grounded after jumping
		input->can_jump = false;

	}

	if (state->state != "OnGround")
	{
		transform->speed.y += gravity->gravity * dt;			     // apply gravity
	}


	//  Implement Variable Jump Height(Cut Jump) using jump_held
	// If the player is airborne, currently moving upwards (negative speed.y),
	// and the jump button is currently NOT held down,
	// immediately stop upward movement.
	if (state->state != "OnGround" && transform->speed.y < 0 && !input->jump_held)
	{
		transform->speed.y = 0;										// Stop upward velocity
	}


	transform->speed.y = std::clamp(transform->speed.y, -m_player_config_.MAXSPEED, m_player_config_.MAXSPEED);




	// ----- horizontal movement -----
	float horizontal_direction = 0.f;
	sf::Vector2f scale = { 2.f , 2.f };
	if (input->right)
	{
		horizontal_direction= 1.f;
		scale = { 2.f, 2.f };

	}
	if (input->left)
	{
		horizontal_direction = -1.f;
		scale = { -2.f, 2.f };

	}
	// else: horizontal_direction remains 0 if both or neither are pressed



	float current_speed;

	if (state->state != "OnGround")
	{
		current_speed = m_player_config_.SPEED *0.4f;			// Slow down in the air
	}
	else
	{
		current_speed = m_player_config_.SPEED;					// Full speed on ground
	}

	// apply horizontal movement
	transform->speed.x = horizontal_direction * current_speed;


	
	// clamp the speed so it never exceeds more than the MaxSpeed
	transform->speed.x = std::clamp(transform->speed.x, -m_player_config_.MAXSPEED, m_player_config_.MAXSPEED);

	// Apply combined velocity(horizontal and vertical) scaled by delta time
	transform->position += transform->speed * dt;
	transform->scale = scale;

	

	

	

	
	
}



void ScenePlay::s_bullet_movement(const float dt)
{
	for (auto& bullet : m_entity_manager_->get_entities("Bullet"))
	{
		auto transform = m_component_manager_->get_component<CTransform>(bullet->get_id());
		transform->position += transform->speed * dt;


		auto window_size = ( sf::Vector2f )m_game_->window()->getSize();

		 if (transform->position.x < -50 || transform->position.x > window_size.x + 50 ||
		    transform->position.y < -50 || transform->position.y > window_size.y + 50) {
		     bullet->destroy(); // Mark bullet for destruction
		 }

	}
}

void ScenePlay::s_lifespan()
{
	//Todo check lifespan of entities that have them and destroy if they go over 
}

void ScenePlay::s_enemy_spawner()
{
}

void ScenePlay::s_collision()
{

	//TOdo: implement bullet / tile collision
	// Todo: Check to see if the player has fallen down a hole (y > height())

	s_player_collision();
}

void ScenePlay::s_player_collision()
{
	
	// Retrieve the player's core components
	auto player_entity = player(); 
	auto player_transform = m_component_manager_->get_component<CTransform>(player_entity->get_id());
	auto player_bb = m_component_manager_->get_component<CBoundingBox>(player_entity->get_id());
	auto player_state = m_component_manager_->get_component<CState>(player_entity->get_id());




	// Basic check if player has necessary components for collision
	if (!player_transform || !player_bb || !player_state)
	 {
		std::cerr << "Player entity missing required components for collision." << std::endl; 
		return;															// Cannot process player collision without these
	 }

	bool land_on_frame = false;
	


	if (( player_transform->position.x - player_bb->half_size.x ) <= 0.f)
	{
		player_transform->position.x += player_bb->half_size.x  - player_transform->position.x;
	}



	for (auto& tile : m_entity_manager_->get_entities("Tile"))
	{

		auto tile_transform = m_component_manager_->get_component<CTransform>(tile->get_id());
		auto tile_bb = m_component_manager_->get_component<CBoundingBox>(tile->get_id());

		if (!tile_transform || !tile_bb)
		{
			continue;
		}



		if (Physics::is_collided(m_component_manager_.get(), player()->get_id(), tile->get_id()))
		{

			sf::Vector2f overlap = Physics::get_overlap(m_component_manager_.get(), player()->get_id(), tile->get_id());

			float push_y = 0.0f;
			float push_x = 0.0f;

			if (overlap.y <= overlap.x)				// vertically
			{
				if (player_transform->position.y < tile_transform->position.y) // player is above the center of tile
				{
					float target_player_center_y = tile_transform->position.y - tile_bb->half_size.y - player_bb->half_size.y;

					player_transform->position.y = target_player_center_y;
					player_transform->speed.y = 0;

					land_on_frame = true;

					
						
					
				}
				else
				{
					push_y = overlap.y;			// push player up
					player_transform->speed.y = 0;	// reset vertical speed
					//player_transform->position.y += push_y;
					//land_on_frame = true;
					
				}

				player_transform->position.y += push_y;	// Apply vertical push
			}
			else   // horizontally
			{
				if (player_transform->position.x < tile_transform->position.x) // player is left of the center of tile
				{
					push_x = -overlap.x;			// push player left
					player_transform->speed.x = 0;	// reset horizontal speed
					
				}
				else
				{
					push_x = overlap.x;				// push player right
					player_transform->speed.x = 0;	// reset horizontal speed
					
					
				}
				player_transform->position.x += push_x;	// Apply horizontal push
			}



			

		}
		float player_current_bottom_y = player_transform->position.y + player_bb->half_size.y;
		float solid_current_top_y_touch = tile_transform->position.y - tile_bb->half_size.y;
		float horizontal_overlap_amount = ( player_bb->half_size.x + tile_bb->half_size.x ) - std::abs(player_transform->position.x - tile_transform->position.x);
		const float touching_tolerance = 0.01f; // Example tolerance

		bool is_touching_this_tile_top =
			( player_current_bottom_y >= solid_current_top_y_touch - touching_tolerance ) &&
			( player_current_bottom_y <= solid_current_top_y_touch + touching_tolerance ) &&
			( horizontal_overlap_amount > touching_tolerance );

		if (is_touching_this_tile_top)
		{
			land_on_frame = true; // <-- Set land_on_frame if currently touching the top
		}
		
	}

	if (land_on_frame) 
	{
		player_state->state = "OnGround"; 
	}
	else 
	{
		
		if (player_state->state == "OnGround")
		{
			player_state->state = "Falling";
		}
		
	}




	for (auto& chest : m_entity_manager_->get_entities("Chest"))
	{
		auto chest_transform = m_component_manager_->get_component<CTransform>(chest->get_id());
		auto chest_bb = m_component_manager_->get_component<CBoundingBox>(chest->get_id());

		// Chests need transform and bounding box for collision
		if (!chest_transform || !chest_bb) { continue; }

		auto overlap_with_chest = Physics::get_overlap(m_component_manager_.get(), player()->get_id(), chest->get_id());

		if (overlap_with_chest.x > 0 && overlap_with_chest.y > 0)
		{
			// --- Collision Response: Destroy Chest, Create Coin ---

			auto coin_spawn_position = chest_transform->position;

			// destroy chest
			chest->destroy();

			// create coin
			auto coin_entity = m_entity_manager_->add_entity("Coin");

		
			sf::Vector2f coin_default_scale = { 3.0f, 3.0f }; // Adjust as needed
			m_component_manager_->add_component<CTransform>(
				coin_entity->get_id(),
				coin_spawn_position, // Position at the chest's location
				coin_default_scale
			);

			std::string coin_anim_name = "Coin"; // Replace with your actual coin animation name
			bool coin_anim_loop = false;

			auto coin_animation_asset = m_game_->get_assets()->get_animation(coin_anim_name);

			if (coin_animation_asset) // Check if the animation asset was found
			{
				m_component_manager_->add_component<CAnimation>(
					coin_entity->get_id(),
					coin_animation_asset,
					coin_anim_loop // Set looping status
				);
				// The s_animation system will then pick up this entity and run its animation
			}
			else
			{
				std::cerr << "Warning: Coin animation asset '" << coin_anim_name << "' not found!" << std::endl;
			}

			auto coin_bb = m_component_manager_->add_component<CBoundingBox>(coin_entity->get_id(), coin_animation_asset->get_size());
		}

	}

	
	
}



void ScenePlay::s_render()
{
	if (m_draw_grid_)
	{
		draw_grid();
	}

	for (auto& bg: m_entity_manager_->get_entities("Background"))
	{
		if (auto transform = m_component_manager_->get_component<CTransform>(bg->get_id()))
		{
			if (auto anim = m_component_manager_->get_component<CAnimation>(bg->get_id()))
			{
				auto sprite = anim->animation->get_sprite();
				sprite->setPosition(transform->position);
				sprite->setScale(transform->scale);
				m_game_->window()->draw(*sprite);
			}
		}
	}


	for (auto& entity : m_entity_manager_->get_entities())
	{
		if (entity->get_tag() == "Background")
		{
			continue;
		}
		if (auto transform = m_component_manager_->get_component<CTransform>(entity->get_id()))
		{
			if (auto anim = m_component_manager_->get_component<CAnimation>(entity->get_id()))
			{
				auto sprite = anim->animation->get_sprite();
				sprite->setPosition(transform->position);
				sprite->setScale(transform->scale);
				m_game_->window()->draw(*sprite);
				
			}
		}
	}

}

void ScenePlay::s_do_action(const Action& action)
{
	if (action.type() == Action::Type::START)
	{
		if (action.name() == Action::Name::PAUSE)
		{
			set_paused(!m_paused_);
		}
		else if (action.name() == Action::Name::QUIT)
		{
			on_end();
		}
		else if (action.name() == Action::Name::RIGHT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->right = true;

		}
		else if (action.name() == Action::Name::UP)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->up = true;
		}
		else if (action.name() == Action::Name::DOWN)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->down = true;
		}
		else if (action.name() == Action::Name::LEFT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->left = true;
		}
		else if (action.name() == Action::Name::SHOOT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->shoot = true;
			m_component_manager_->get_component<CInput>(player()->get_id())->can_shoot = true;
			
		}
		else if (action.name() == Action::Name::JUMP)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->can_jump = true;
			m_component_manager_->get_component<CInput>(player()->get_id())->jump_held = true;
		}
		
	}
	else
	{
		 if (action.name() == Action::Name::RIGHT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->right = false;

		}
		else if (action.name() == Action::Name::UP)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->up = false;
		}
		else if (action.name() == Action::Name::DOWN)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->down = false;
		}
		else if (action.name() == Action::Name::LEFT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->left = false;
		}
		else if (action.name() == Action::Name::SHOOT)
		{
			m_component_manager_->get_component<CInput>(player()->get_id())->shoot = false;
		}
		else if (action.name() == Action::Name::JUMP)
		{
			 //Do NOT set can_jump = false here.s_player_movement consumes it.
			m_component_manager_->get_component<CInput>(player()->get_id())->jump_held =false ;
		}
	}
}

void ScenePlay::s_gui()
{
}


void ScenePlay::on_end()
{
	// when the scene end this function call m_game.change_scene to take back to main menu scene
}

void ScenePlay::set_paused(const bool paused)
{
	m_paused_ = paused;
}



