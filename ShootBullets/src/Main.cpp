

#include <SFML/Graphics.hpp>

#include "Game.h"



int main()
{
	std::unique_ptr<StateManager> state_manager = std::make_unique<StateManager>();
	std::unique_ptr<TextureManager> texture_manager = std::make_unique<TextureManager>();
	std::unique_ptr<EntityManager> entity_manager = std::make_unique<EntityManager>();

	std::unique_ptr<ComponentManager> component_manager = std::make_unique<ComponentManager>();


	

	std::unique_ptr<Game> game = std::make_unique<Game>("../Configs/ConfigFile.ini",state_manager.get(), texture_manager.get(), entity_manager.get() , component_manager.get());

	game->run();

	
}
