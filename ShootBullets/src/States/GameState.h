#pragma once

#include"State.h"

/// <summary>
/// this is game state that all the game class functions will run
/// </summary>

class TextureManager;
class CSprite;
class EntityManager;
class ComponentManager;

class GameState :
	public State
{
private:




	void bind_keys() override;
	void init_bind_keys();


public:
	GameState(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager ,EntityManager* entity_manager ,ComponentManager* component_manager);
	virtual ~GameState() = default;


	// override functions that must be implemented from State base class

	void end_state() override;
	void update_player();
	void update_input(const float& dt) override;
	void update(const float& dt) override;
	void render(sf::RenderTarget* target = nullptr) override;


};



