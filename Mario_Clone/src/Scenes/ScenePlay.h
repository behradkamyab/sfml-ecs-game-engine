#pragma once
#include <memory>
#include <SFML/System/Vector2.hpp>

#include "Scene.hpp"


class Entity;

class ScenePlay : public Scene
{
	struct player_config
	{
		float X, Y, CX, CY, SPEED, MAXSPEED, JUMP, GRAVITY; bool IS_GROUNDED = true;
		std::string WEAPON;
	};

protected:
	const float				m_ground_y_value_ = 672.f;
	std::string				m_level_path_;
	player_config			m_player_config_;
	bool					m_draw_textures_ = true;
	bool					m_draw_collision_ = false;
	bool					m_draw_grid_ = true;
	const sf::Vector2f		m_grid_size_ = { 64.f , 64.f };



	void init(const std::string& level_path);
	void load_level(const std::string& file_name);




	sf::Vector2f grid_to_mid_pixel(float x, float y, const sf::Vector2f& size, const sf::Vector2f& scale);
	const std::shared_ptr<Entity>& player();

	void create_background(const std::string& anim_name);
	void create_ground(float x, float y);
	void create_tile(const std::string& anim_name ,float x, float y);
	void create_chest(const std::string& anim_name, float x, float y);
	void create_dec(const std::string& anim_name ,float x, float y);
	void spawn_player();
	void spawn_bullets(std::shared_ptr<Entity> entity);
	void draw_grid();

	void s_animation();
	void s_movement(const float dt);
	void s_player_movement(const float dt);
	void s_bullet_movement(const float dt);
	void s_lifespan();
	void s_enemy_spawner();
	void s_collision();
	void s_player_collision();
	void s_render() override;
	void s_do_action(const Action& action) override;
	void s_gui();
	void on_end();



	void set_paused(const bool paused);
public:

	
	ScenePlay(GameEngine* game_engine, const std::string& level_path);
	~ScenePlay() = default;


	void update(const float dt) override;
	
};







