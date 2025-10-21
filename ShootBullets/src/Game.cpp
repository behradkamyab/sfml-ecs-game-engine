#include "Game.h"

#include <imgui.h>
#include <imgui-SFML.h> 

#include "Components/CCollision.hpp"
#include "Components/CInput.hpp"
#include "Components/CLifespan.hpp"
#include "Components/CShape.hpp"
#include "Components/CTransform.hpp"
#include "States/MainMenuState.h"


Game::Game(const std::string& config_file, StateManager* state_manager, TextureManager* texture_manager, EntityManager* entity_manager, ComponentManager* component_manager) :
	m_text_(m_font_),
	m_state_manager_(state_manager),
	m_texture_manager_(texture_manager),
	m_entity_manager_(entity_manager),
	m_component_manager_(component_manager)

{
	init(config_file);
}

Game::~Game()
{
	ImGui::SFML::Shutdown();
	m_window_.reset();
}

void Game::init(const std::string& config_path)
{

	parse_config(config_path);

	if (m_game_config_.FS)
	{
		m_window_ = std::make_unique<sf::RenderWindow>(
			sf::VideoMode({ m_game_config_.W , m_game_config_.H }),
			"Shoot Bullets",										// Initialize the render window with window mode
			sf::Style::Default,
			sf::State::Fullscreen
		);
	}
	else
	{
		m_window_ = std::make_unique<sf::RenderWindow>(
			sf::VideoMode({ m_game_config_.W , m_game_config_.H }),
			"Shoot Bullets",										// Initialize the render window with full-screen mode
			sf::Style::Default,
			sf::State::Windowed
		);
	}
	

	m_window_->setFramerateLimit(m_game_config_.FL);				// Set the frame rate to 120

	ImGui::SFML::Init(*m_window_);								// Initialize the ImGui with the m_window_

																	// Scale the ImGui UI and text by 2
	ImGui::GetStyle().ScaleAllSizes(2.0f);
	ImGui::GetIO().FontGlobalScale = 2.0f;


	spawn_player();
}

void Game::parse_config(const std::string& config_path)
{
	std::ifstream stream(config_path);
	std::string line;
	while (std::getline(stream,line))
	{
		std::istringstream iss(line);
		std::string type;
		iss >> type;
		if (type == "Window")
		{
			unsigned w, h, fl, fs;
			iss >> w >> h >> fl >> fs;
			m_game_config_.W  = w;
			m_game_config_.H  = h;
			m_game_config_.FS = fs;
			m_game_config_.FL = fl;
		}
		else if (type == "Font")
		{
			int f, s, r, g, b;
			iss >> f >> s >> r >> g >> b;
			m_font_config_.F = f;
			m_font_config_.S = s;
			m_font_config_.R = r;
			m_font_config_.G = f;
			m_font_config_.B = b;
			
		}else if (type == "Player")
		{
			float sr, cr, s, ot; int fr, fg, fb, o_r, og, ob, v;
			iss >> sr >> cr >> s >> ot >>fr >> fg >> fb >> o_r >> og >> ob >> v;
			m_player_config_.SR	= sr;
			m_player_config_.CR	= cr;
			m_player_config_.S	= s;
			m_player_config_.OT = ot;
			m_player_config_.FR = fr;
			m_player_config_.FG = fg;
			m_player_config_.FB = fb;
			m_player_config_.OR = o_r;
			m_player_config_.OG = og;
			m_player_config_.OB = ob;
			m_player_config_.V  = v;
		}else if (type == "Enemy")
		{
			float sr, cr, smin, smax,ve_min,ve_max ,ot; int o_r, og, ob, vmin, vmax, l, si;
			iss >> sr >> cr >> smin >> smax >> ve_min >> ve_max >>o_r >> og >> ob >> ot >> vmin >> vmax >> l >> si;
			m_enemy_config_.SR	 = sr;
			m_enemy_config_.CR   = cr;
			m_enemy_config_.SMIN = smin;
			m_enemy_config_.SMAX = smax;
			m_enemy_config_.VEMIN = ve_min;
			m_enemy_config_.VEMAX = ve_max;
			m_enemy_config_.OR   = o_r;
			m_enemy_config_.OG   = og;
			m_enemy_config_.OB   = ob;
			m_enemy_config_.OT   = ot;
			m_enemy_config_.VMIN = vmin;
			m_enemy_config_.VMAX = vmax;
			m_enemy_config_.L = l;
			m_enemy_config_.SI = si;
		}else if (type == "Bullet")
		{
			float sr, cr, s, ot;	int fr, fg, fb, o_r, og, ob, v, l, cf;
			iss >> sr >> cr >> s >> ot >> fr >> fg >> fb >> o_r >> og >> ob >> v >> l >> cf;
			m_bullet_config_.SR = sr;
			m_bullet_config_.CR = cr;
			m_bullet_config_.S  = s ;
			m_bullet_config_.FR = fr;
			m_bullet_config_.FG = fg;
			m_bullet_config_.FB = fb;
			m_bullet_config_.OR = o_r;
			m_bullet_config_.OG = og;
			m_bullet_config_.OB = ob;
			m_bullet_config_.OT = ot;
			m_bullet_config_.V  = v;
			m_bullet_config_.L  = l;
			m_bullet_config_.CF = cf;
		}

	}
}

void Game::set_paused(bool paused)
{
	m_paused_ = paused;
}

void Game::s_movement()
{
	
	player_s_movement();    // move the player based on the input component


	enemy_s_movement();
	small_enemy_s_movement();
	bullet_s_movement();

}

void Game::s_user_input()
{
	if (!m_paused_)
	{
		
		auto* input = m_component_manager_->get_component<CInput>(player()->get_id());
		if (input)
		{
			// Reset all movement inputs first
			input->up    = false;
			input->down  = false;
			input->left	 = false;
			input->right = false;
			input->shoot = false;


			input->up	 = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
			input->left  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
			input->right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
			input->down  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
			input->shoot = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

		}
		if ( input->shoot && ( m_current_frame_ - m_last_shoot_ >= m_bullet_config_.CF ))
		{
			
			sf::Vector2f mouse_pos = m_window_->mapPixelToCoords(sf::Mouse::getPosition(*m_window_));
			spawn_bullets(player(),mouse_pos);
			m_last_shoot_ = m_current_frame_;
		}
	}
}

void Game::s_life_span()
{

	bullet_s_life_span();
	small_enemy_s_life_span();

	
}

void Game::s_render()
{
	m_window_->clear();
	draw_grid();

	auto& entities = m_entity_manager_->get_entities();			  // get all entities
	for (auto& entity: entities)
	{
		auto* transform = m_component_manager_->get_component<CTransform>(entity->get_id());
		auto* shape = m_component_manager_->get_component<CShape>(entity->get_id());	 //check if that entity has Ctransform and Cshape		
		if (transform && shape)
		{
			
			shape->circle_shape.setPosition(transform->position);				// set the position of the circle with position of CTransform
			transform->angle += 1.0f;
			shape->circle_shape.setRotation(sf::degrees(transform->angle));
			m_window_->draw(shape->circle_shape);								
		}
	}
	
	ImGui::SFML::Render(*m_window_);

	m_window_->display();
}

void Game::s_gui()
{
	// Window dimensions
	const float windowWidth = 300.0f;
	const float margin = 10.0f;
	const ImVec2 windowPos(m_window_->getSize().x - windowWidth - margin, margin);

	// Show pause indicator if paused
	if (m_paused_)
	{
		ImGui::Begin("PAUSED", nullptr,
					 ImGuiWindowFlags_NoMove |
					 ImGuiWindowFlags_NoDecoration |
					 ImGuiWindowFlags_AlwaysAutoResize);

		ImGui::SetWindowPos(ImVec2(
			m_window_->getSize().x / 2 - ImGui::GetWindowWidth() / 2,
			m_window_->getSize().y / 2 - ImGui::GetWindowHeight() / 2));

		ImGui::TextColored(ImVec4(1, 0, 0, 1), "GAME PAUSED");
		ImGui::Text("Press ESC to continue");
		ImGui::End();
	}else
	{
		// Main GUI window (right side)
		ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(windowWidth, m_window_->getSize().y - 2 * margin));

		ImGui::Begin("Geometry Wars");
		// ===== SYSTEM TOGGLES =====
		if (ImGui::CollapsingHeader("System Controls", ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::Checkbox("Movement System", &m_systems_active_[( size_t )SYSTEM::MOVEMENT]);
			ImGui::Checkbox("Collision System", &m_systems_active_[( size_t )SYSTEM::COLLISION]);
			ImGui::Checkbox("Enemy Spawner", &m_systems_active_[( size_t )SYSTEM::ENEMYSPAWNER]);
			ImGui::Checkbox("Lifespan System", &m_systems_active_[( size_t )SYSTEM::LIFESPAN]);
		}


		// ===== ENEMY CONTROLS =====
		if (ImGui::CollapsingHeader("Enemy Controls"))
		{
			static int spawn_interval = m_enemy_config_.SI;
			if (ImGui::SliderInt("Spawn Interval", &spawn_interval, 10, 500))
			{
				m_enemy_config_.SI = spawn_interval;
			}

			if (ImGui::Button("Spawn Enemy"))
			{
				spawn_enemy();
			}
		}

		// ===== ENTITY LIST =====
		if (ImGui::CollapsingHeader("All Entities", ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::BeginChild("EntityList", ImVec2(0, 200), true);

			static int selected_entity = -1;
			int idx = 0;

			for (auto& e : m_entity_manager_->get_entities())
			{
				auto tag = e->get_tag();
				auto transform = m_component_manager_->get_component<CTransform>(e->get_id());

				if (ImGui::Selectable(
					( "[" + std::to_string(e->get_id()) + "] " + tag ).c_str(),
					selected_entity == idx))
				{
					selected_entity = idx;
				}

				if (transform)
				{
					ImGui::SameLine(150);
					ImGui::Text("(%.1f, %.1f)", transform->position.x, transform->position.y);
				}

				idx++;
			}

			if (selected_entity != -1 &&
				selected_entity < m_entity_manager_->get_entities().size() &&
				ImGui::Button("Destroy Selected"))
			{
				m_entity_manager_->get_entities()[selected_entity]->destroy();
				selected_entity = -1;
			}

			ImGui::EndChild();
		}

		// ===== ENTITIES BY TAG =====
		if (ImGui::CollapsingHeader("Entities by Tag"))
		{
			std::unordered_map<std::string, std::vector<std::shared_ptr<Entity>>> tagged_entities;
			for (auto& e : m_entity_manager_->get_entities())
			{
				tagged_entities[e->get_tag()].push_back(e);
			}

			for (auto& [tag, entities] : tagged_entities)
			{
				if (ImGui::TreeNode(tag.c_str()))
				{
					for (auto& e : entities)
					{
						auto transform =m_component_manager_->get_component<CTransform>(e->get_id());
						ImGui::Text("[%d] %s (%.1f, %.1f)",
									e->get_id(),
									tag.c_str(),
									transform ? transform->position.x : 0,
									transform ? transform->position.y : 0);
					}
					ImGui::TreePop();
				}
			}
		}

		ImGui::End();
		
	}
}

void Game::s_enemy_spawner()
{

	if (m_current_frame_ - m_last_enemy_spawn_ > m_enemy_config_.SI)
	{
		spawn_enemy();
	}

}

void Game::s_collision()
{

	player_s_collision();

	enemy_s_collision();


}

void Game::spawn_player()
{
	// spawn the player in the middle of the window (position)
	auto player = m_entity_manager_->add_entity("player");


	m_component_manager_->add_component<CTransform>(player->get_id(), sf::Vector2f({m_game_config_.H / 2.0f ,m_game_config_.H / 2.0f }), sf::Vector2f({ 1.0f , 1.0f }), 10.f, m_player_config_.S);

	m_component_manager_->add_component<CShape>(player->get_id(), m_player_config_.SR,  m_player_config_.V, sf::Color(m_player_config_.FR,m_player_config_.FG,m_player_config_.FB , 255), sf::Color(m_player_config_.OR, m_player_config_.OG, m_player_config_.OB , 255), m_player_config_.OT);

	m_component_manager_->add_component<CInput>(player->get_id());

	m_component_manager_->add_component<CCollision>(player->get_id(), m_player_config_.CR);

}

void Game::spawn_enemy()
{

	const float window_width = static_cast< float >( m_game_config_.W );
	const float window_height = static_cast< float >( m_game_config_.H );

	float rand_x = random_float(m_enemy_config_.CR, window_width);
	float rand_y = random_float(m_enemy_config_.CR, window_height);
	float rand_velocity_x = random_float(m_enemy_config_.VEMIN, m_enemy_config_.VEMAX);
	float rand_velocity_y = random_float(m_enemy_config_.VEMIN, m_enemy_config_.VEMAX);
	float rand_speed = random_float(m_enemy_config_.SMIN, m_enemy_config_.SMAX);
	int rand_points = random_int(m_enemy_config_.VMIN, m_enemy_config_.VMAX);
	int rand_r = random_int(0, 255);
	int rand_g = random_int(0, 255);
	int rand_b = random_int(0, 255);

	auto enemy = m_entity_manager_->add_entity("enemy");

	m_component_manager_->add_component<CTransform>(enemy->get_id(), sf::Vector2f({ rand_x , rand_y }), sf::Vector2f({ rand_velocity_x , rand_velocity_y }), 0.f,rand_speed);

	m_component_manager_->add_component<CShape>(enemy->get_id(), m_enemy_config_.SR, rand_points, sf::Color(rand_r,rand_g,rand_b , 255), sf::Color(m_enemy_config_.OR, m_enemy_config_.OG, m_enemy_config_.OB , 255), m_enemy_config_.OT);

	m_component_manager_->add_component<CCollision>(enemy->get_id(), m_enemy_config_.CR);
	// record when the most recent enemy was spawned
	m_last_enemy_spawn_ = m_current_frame_;

}

void Game::spawn_small_enemies(std::shared_ptr<Entity> enemy)
{

	auto* enemy_transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
	auto* enemy_shape = m_component_manager_->get_component<CShape>(enemy->get_id());
	auto* enemy_collision = m_component_manager_->get_component<CCollision>(enemy->get_id());

	//Calculate small enemies properties
	const size_t vertices = enemy_shape->circle_shape.getPointCount();
	const float angle_step = 360.0f / static_cast< float >(vertices);	// Degrees between each small enemy
	const float small_radius = enemy_collision->radius / 2.0f;
	const float small_speed = enemy_transform->speed * 1.2f;			// 20% faster than original
	const sf::Color color = enemy_shape->circle_shape.getFillColor();

	for (size_t i = 0; i < vertices ;i++)
	{
		auto small_enemy = m_entity_manager_->add_entity("small_enemy");

		// Calculate direction (convert degrees to radians)
		float angle_deg = i * angle_step;
		float angle_rad = angle_deg * ( 3.14159f / 180.0f );
		sf::Vector2f direction(std::cos(angle_rad), std::sin(angle_rad));

		m_component_manager_->add_component<CTransform>(
			small_enemy->get_id(),
			enemy_transform->position,						// Spawn at parent's position
			direction * small_speed,							// Velocity (direction * speed)
			angle_deg,										// Facing angle (degrees)
			small_speed											// Movement speed
		);

		m_component_manager_->add_component<CShape>(
			small_enemy->get_id(),
			small_radius,										// Half size
			vertices,											// Same vertex count
			color,												// Same color
			enemy_shape->circle_shape.getOutlineColor(),		// Same outline
			m_enemy_config_.OT								// Same outline thickness
		);

		m_component_manager_->add_component<CCollision>(
			small_enemy->get_id(),
			small_radius
		);
		m_component_manager_->add_component<CLifespan>(
			small_enemy->get_id(),
			m_enemy_config_.L
		);
			
	}
}


void Game::spawn_bullets(const std::shared_ptr<Entity>& player, const sf::Vector2f& target)
{
	
	auto* player_transform = m_component_manager_->get_component<CTransform>(player->get_id());

	const float speed = m_bullet_config_.S;
	if (player_transform)
	{
		sf::Vector2f direction = target - player_transform->position;    //Calculate the direction (b - a)
		if (direction.x != 0.f && direction.y != 0.f)
		{
			float length = direction.length();
			if (length == 0)
			{
				
				direction = sf::Vector2f(1.0f, 0.f);				//Normalized vector
			}else
			{
				direction = direction / length;							//Normalized vector
			}
			sf::Vector2f velocity = direction * speed;					//Velocity

			auto bullet = m_entity_manager_->add_entity("bullet");
			m_component_manager_->add_component<CTransform>(bullet->get_id(), sf::Vector2f(player_transform->position), sf::Vector2f(velocity), 10.f, speed);

			m_component_manager_->add_component<CShape>(bullet->get_id(), m_bullet_config_.SR, m_bullet_config_.V, sf::Color(m_bullet_config_.FR, m_bullet_config_.FG, m_bullet_config_.FB), sf::Color(m_bullet_config_.OR, m_bullet_config_.OG, m_bullet_config_.OB), m_bullet_config_.OT);


			m_component_manager_->add_component<CCollision>(bullet->get_id(), m_bullet_config_.CR);
			m_component_manager_->add_component<CLifespan>(bullet->get_id(), m_bullet_config_.L);

		}
	}

	



}

void Game::spawn_special_weapon(const std::shared_ptr<Entity>& player)
{

	//Todo implement your own special weapon
}





std::shared_ptr<Entity> Game::player()
{
	auto& player = m_entity_manager_->get_entities("player");
	return player.front();
}

void Game::player_s_movement()
{

	auto* player_input = m_component_manager_->get_component<CInput>(player()->get_id());
	auto* player_transform = m_component_manager_->get_component<CTransform>(player()->get_id());

	if (player_input && player_transform)
	{
		// Reset velocity
		player_transform->velocity = sf::Vector2f(0.f, 0.f);

		// Calculate movement direction (normalized)
		sf::Vector2f direction = sf::Vector2f({ 0.f, 0.f });
		if (player_input->up)	 direction.y -= 1.f;
		if (player_input->down)  direction.y += 1.f;
		if (player_input->left)  direction.x -= 1.f;
		if (player_input->right) direction.x += 1.f;

		// Normalize diagonal movement
		if (direction.x != 0.f && direction.y != 0.f)
		{
			float length = direction.length();
			direction = direction / length;
		}

		// Apply velocity (direction * speed)
		player_transform->velocity = direction * player_transform->speed;

		// Update position (velocity * time)
		player_transform->position += player_transform->velocity;

	}
}

void Game::player_s_collision()
{
	player_window_collision();
	player_enemy_collision();
	player_small_enemy_collision();
	bullet_enemy_s_collision();
	bullet_small_enemy_s_collision();
}

void Game::player_window_collision()
{

	auto cr = m_component_manager_->get_component<CCollision>(player()->get_id());
	auto player_pos = m_component_manager_->get_component<CTransform>(player()->get_id());
	auto player_shape = m_component_manager_->get_component<CShape>(player()->get_id());
	if (cr && player_pos && player_shape)
	{

		const float window_width = static_cast< float >( m_window_->getSize().x );
		const float window_height = static_cast< float >( m_window_->getSize().y );
		if (player_pos->position.x - cr->radius < 0.f)
		{
			player_pos->position.x = cr->radius;				// Keep player's edge at x=0

		}
		if (player_pos->position.x + cr->radius > window_width)
		{
			player_pos->position.x = window_width - cr->radius; // Keep player's edge at x=window_width

		}


		if (player_pos->position.y - cr->radius < 0.f)
		{
			player_pos->position.y = cr->radius;				// Keep player's edge at y=0

		}
		if (player_pos->position.y + cr->radius > window_height)
		{
			player_pos->position.y = window_height - cr->radius; // Keep player's edge at y=window_height

		}

		player_shape->circle_shape.setPosition(player_pos->position);
	}
}

void Game::player_enemy_collision()
{
	auto* player_transform = m_component_manager_->get_component<CTransform>(player()->get_id());
	auto* player_collision = m_component_manager_->get_component<CCollision>(player()->get_id());
	auto& enemies = m_entity_manager_->get_entities("enemy");
	for (auto& enemy :enemies)
	{
		auto* enemy_transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
		auto* enemy_collision = m_component_manager_->get_component<CCollision>(enemy->get_id());

		if (player_transform && player_collision && enemy_transform && enemy_collision)
		{
			// Calculate distance between centers
			float dx = player_transform->position.x - enemy_transform->position.x;
			float dy = player_transform->position.y - enemy_transform->position.y;
			float distance_sq = dx * dx + dy * dy;
			// Sum of collision radii (squared for optimization)
			float radius_sum = player_collision->radius + enemy_collision->radius;
			float radius_sum_sq = radius_sum * radius_sum;
			if (distance_sq < radius_sum_sq)
			{
				spawn_small_enemies(enemy);
				enemy->destroy();
			}
		}
	}
}
void Game::player_small_enemy_collision()
{
	auto* player_transform = m_component_manager_->get_component<CTransform>(player()->get_id());
	auto* player_collision = m_component_manager_->get_component<CCollision>(player()->get_id());
	auto& enemies = m_entity_manager_->get_entities("small_enemy");
	for (auto& enemy : enemies)
	{
		auto* enemy_transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
		auto* enemy_collision = m_component_manager_->get_component<CCollision>(enemy->get_id());

		if (player_transform && player_collision && enemy_transform && enemy_collision)
		{
			// Calculate distance between centers
			float dx = player_transform->position.x - enemy_transform->position.x;
			float dy = player_transform->position.y - enemy_transform->position.y;
			float distance_sq = dx * dx + dy * dy;
			// Sum of collision radii (squared for optimization)
			float radius_sum = player_collision->radius + enemy_collision->radius;
			float radius_sum_sq = radius_sum * radius_sum;
			if (distance_sq < radius_sum_sq)
			{

				enemy->destroy();
			}
		}
	}
}



void Game::enemy_s_movement()
{
	auto& enemies = m_entity_manager_->get_entities("enemy");
	for (auto& enemy : enemies)
	{
		auto* transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
		float length = transform->velocity.length();
		transform->velocity = transform->velocity / length;
		transform->velocity = transform->velocity * transform->speed;
		transform->position += transform->velocity;
	}
}

void Game::small_enemy_s_movement()
{
	auto& enemies = m_entity_manager_->get_entities("small_enemy");
	for (auto& enemy : enemies)
	{
		auto* transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
		float length = transform->velocity.length();
		transform->velocity = transform->velocity / length;
		transform->velocity = transform->velocity * transform->speed;
		transform->position += transform->velocity;
	}

}

void Game::small_enemy_s_life_span()
{
	auto& enemies = m_entity_manager_->get_entities("small_enemy");
	for (auto& enemy: enemies)
	{
		if (auto* cl = m_component_manager_->get_component<CLifespan>(enemy->get_id()))
		{

			if (--cl->remaining <= 0)
			{

				enemy->destroy();
			}
			else if (auto* shape = m_component_manager_->get_component<CShape>(enemy->get_id()))
			{
				// Calculate alpha value(0 - 255)
				float alpha = ( static_cast< float >( cl->remaining ) / cl->lifespan ) * 255;
				alpha = std::clamp(alpha, 0.f, 255.f); // Ensure valid range

				// Get original color (preserving RGB)
				sf::Color originalColor = shape->circle_shape.getFillColor();
				// Apply new alpha while preserving RGB
				originalColor.a = static_cast< std::uint8_t >( alpha );
				shape->circle_shape.setFillColor(originalColor);

				// Fade outline too
				sf::Color outlineColor = shape->circle_shape.getOutlineColor();
				outlineColor.a = static_cast< std::uint8_t >( alpha );
				shape->circle_shape.setOutlineColor(outlineColor);
			}
		}
	}
}

void Game::enemy_s_collision()
{
	enemy_window_collision();
}

void Game::enemy_window_collision()
{

	// using dot product

	// window has 4 boundaries: left N(1,0), right N(-1,0) , top N(0,1) , bottom N(0,-1) 
	auto& enemies = m_entity_manager_->get_entities("enemy");
	for (auto& enemy : enemies)
	{
		auto* cr = m_component_manager_->get_component<CCollision>(enemy->get_id());
		auto* transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
		auto* shape = m_component_manager_->get_component<CShape>(enemy->get_id());
		if (cr && transform && shape)
		{
			const float window_width = static_cast< float >( m_window_->getSize().x );
			const float window_height = static_cast< float >( m_window_->getSize().y );

			// ------Left Boundary----- N(1,0)
			if (transform->position.x - cr->radius < 0.f)
			{
				transform->position.x = cr->radius;											//  Keep enemy's edge at x=0
				sf::Vector2f N(1.0f, 0.0f);												// normal vector to the right
				float dot = transform->velocity.x * N.x + transform->velocity.y * N.y;		// dot
				transform->velocity -= 2.f * dot * N;										// Reflect velocity

			}

			// ------Right Boundary----- N(-1,0)
			if (transform->position.x + cr->radius > window_width)
			{
				transform->position.x = window_width - cr->radius;							// Keep enemy's edge at x=window_width
				sf::Vector2f N(-1.0f, 0.0f);											// normal vector to the left
				float dot = transform->velocity.x * N.x + transform->velocity.y * N.y;		// dot
				transform->velocity -= 2.f * dot * N;

			}

			// ------Top Boundary----- N(0,1)
			if (transform->position.y - cr->radius < 0.f)
			{
				transform->position.y = cr->radius;											// Keep enemy's edge at y=0
				sf::Vector2f N(0.0f, 1.0f);											// normal vector to the bottom
				float dot = transform->velocity.x * N.x + transform->velocity.y * N.y;		// dot
				transform->velocity -= 2.f * dot * N;

			}
			// ------Bottom Boundary----- N((0,-1)
			if (transform->position.y + cr->radius > window_height)
			{
				transform->position.y = window_height - cr->radius;							// Keep enemy's edge at y=window_height
				sf::Vector2f N(0.0f, -1.0f);											// normal vector to the top
				float dot = transform->velocity.x * N.x + transform->velocity.y * N.y;		// dot
				transform->velocity -= 2.f * dot * N;

			}

			shape->circle_shape.setPosition(transform->position);

		}
	}
}



void Game::bullet_s_movement()
{

	auto& bullets = m_entity_manager_->get_entities("bullet");
	for (auto& bullet : bullets)
	{
		auto* transform = m_component_manager_->get_component<CTransform>(bullet->get_id());
		float length = transform->velocity.length();
		transform->velocity = transform->velocity / length;
		transform->velocity = transform->velocity * transform->speed;
		transform->position += transform->velocity;
	}
}

void Game::bullet_s_life_span()
{
	auto& bullets = m_entity_manager_->get_entities("bullet");
	for (auto& b : bullets)
	{
		if (auto* cl = m_component_manager_->get_component<CLifespan>(b->get_id()))
		{

			if (--cl->remaining <= 0)
			{

				b->destroy();
			}
			else if (auto* shape = m_component_manager_->get_component<CShape>(b->get_id()))
			{
				// Calculate alpha value(0 - 255)
				float alpha = ( static_cast< float >( cl->remaining ) / cl->lifespan ) * 255;
				alpha = std::clamp(alpha, 0.f, 255.f); // Ensure valid range

				// Get original color (preserving RGB)
				sf::Color originalColor = shape->circle_shape.getFillColor();
				// Apply new alpha while preserving RGB
				originalColor.a = static_cast< std::uint8_t >( alpha );
				shape->circle_shape.setFillColor(originalColor);

				// Fade outline too
				sf::Color outlineColor = shape->circle_shape.getOutlineColor();
				outlineColor.a = static_cast< std::uint8_t >( alpha );
				shape->circle_shape.setOutlineColor(outlineColor);
			}
		}
	}
}

void Game::bullet_enemy_s_collision()
{

	auto& bullets = m_entity_manager_->get_entities("bullet");
	for (auto& bullet : bullets)
	{
		auto* bullet_transform = m_component_manager_->get_component<CTransform>(bullet->get_id());
		auto* bullet_collision = m_component_manager_->get_component<CCollision>(bullet->get_id());
		auto& enemies = m_entity_manager_->get_entities("enemy");
		for (auto& enemy : enemies)
		{
			auto* enemy_transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
			auto* enemy_collision = m_component_manager_->get_component<CCollision>(enemy->get_id());

			if (bullet_transform && bullet_collision && enemy_transform && enemy_collision)
			{
				// Calculate distance between centers
				float dx = bullet_transform->position.x - enemy_transform->position.x;
				float dy = bullet_transform->position.y - enemy_transform->position.y;
				float distance_sq = dx * dx + dy * dy;
				// Sum of collision radii (squared for optimization)
				float radius_sum = bullet_collision->radius + enemy_collision->radius;
				float radius_sum_sq = radius_sum * radius_sum;
				if (distance_sq < radius_sum_sq)
				{
					spawn_small_enemies(enemy);
					enemy->destroy();
				}
			}
		}

	}
	
	
}

void Game::bullet_small_enemy_s_collision()
{
	auto& bullets = m_entity_manager_->get_entities("bullet");
	for (auto& bullet : bullets)
	{
		auto* bullet_transform = m_component_manager_->get_component<CTransform>(bullet->get_id());
		auto* bullet_collision = m_component_manager_->get_component<CCollision>(bullet->get_id());
		auto& enemies = m_entity_manager_->get_entities("small_enemy");
		for (auto& enemy : enemies)
		{
			auto* enemy_transform = m_component_manager_->get_component<CTransform>(enemy->get_id());
			auto* enemy_collision = m_component_manager_->get_component<CCollision>(enemy->get_id());

			if (bullet_transform && bullet_collision && enemy_transform && enemy_collision)
			{
				// Calculate distance between bullet and enemy
				float dx = bullet_transform->position.x - enemy_transform->position.x;
				float dy = bullet_transform->position.y - enemy_transform->position.y;
				float distance_sq = dx * dx + dy * dy; // square root
				// Sum of collision radii (squared for optimization)
				float radius_sum = bullet_collision->radius + enemy_collision->radius;
				float radius_sum_sq = radius_sum * radius_sum;
				if (distance_sq < radius_sum_sq)
				{

					enemy->destroy();
				}
			}
		}

	}
}

void Game::draw_grid()
{
	// Grid lines (as before)
	sf::VertexArray gridLines{ sf::PrimitiveType::Lines };
	sf::Color gridColor{ 255, 255, 255, 50 };

	// Vertical lines
	for (int x = 0; x <= m_window_->getSize().x; x += 64)
	{
		gridLines.append(sf::Vertex{ sf::Vector2f{static_cast< float >( x ), 0.f}, gridColor });
		gridLines.append(sf::Vertex{ sf::Vector2f{static_cast< float >( x ), static_cast< float >( m_window_->getSize().y )}, gridColor });
	}

	// Horizontal lines
	for (int y = 0; y <= m_window_->getSize().y; y += 64)
	{
		gridLines.append(sf::Vertex{ sf::Vector2f{0.f, static_cast< float >( y )}, gridColor });
		gridLines.append(sf::Vertex{ sf::Vector2f{static_cast< float >( m_window_->getSize().x ), static_cast< float >( y )}, gridColor });
	}
	m_window_->draw(gridLines);

	// Cell coordinate labels
	sf::Font font;
	if (!font.openFromFile("C:/Windows/Fonts/Arial.ttf"))
	{
		std::cerr << "Failed to load font!\n";
		return;
	}

	sf::Text cellText(font);
	cellText.setFont(font);
	cellText.setCharacterSize(12);
	cellText.setFillColor(sf::Color::Green);

	// Calculate grid dimensions (round up to include partial cells)
	constexpr int cellSize = 64;
	const int cols = ( m_window_->getSize().x + cellSize - 1 ) / cellSize;
	const int rows = ( m_window_->getSize().y + cellSize - 1 ) / cellSize;

	// Label each cell
	for (int y = 0; y < rows; ++y)
	{
		for (int x = 0; x < cols; ++x)
		{
			std::string coord = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
			cellText.setString(coord);
			cellText.setPosition(
				{ static_cast< float >(x * cellSize + 2),  // X position + small offset
				static_cast< float >(y * cellSize + 2)   // Y position + small offset
				});
			m_window_->draw(cellText);
		}
	}
}


void Game::run()
{

	while (m_running_)
	{
		while (const std::optional event = m_window_->pollEvent())
		{
			ImGui::SFML::ProcessEvent(*m_window_ , event.value()); // Process events for ImGui first
			if (!ImGui::GetIO().WantCaptureKeyboard && !ImGui::GetIO().WantCaptureMouse)
			{
				if (event->is<sf::Event::Closed>())
				{
					m_window_->close();
				}
				else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
				{
					if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
						set_paused(!m_paused_);					// toggle pause state
				}
			}
			
		}
		// always update these systems (even when paused)
		ImGui::SFML::Update(*m_window_, m_delta_clock_.restart());
		m_entity_manager_->update();
		m_component_manager_->update();
		s_user_input();										// So we can still unpause
										

		if (!m_paused_)
		{
			if (m_systems_active_[static_cast<size_t>(SYSTEM::ENEMYSPAWNER)]) s_enemy_spawner();
			if (m_systems_active_[static_cast<size_t>(SYSTEM::MOVEMENT)])	   s_movement();
			if (m_systems_active_[static_cast<size_t>(SYSTEM::COLLISION)])    s_collision();
			if (m_systems_active_[static_cast<size_t>(SYSTEM::LIFESPAN)])     s_life_span();
			m_current_frame_++;								// only increment when is not paused

		}
		s_gui();
		s_render();
	


		
	}
}
