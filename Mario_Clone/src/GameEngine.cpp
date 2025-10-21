#include"GameEngine.h"

#include <fstream>
#include <sstream>

#include "Action.hpp"
#include "Scenes/ScenePlay.h"

GameEngine::GameEngine(const std::string& config_path)
{
	parse_config(config_path);

}


void GameEngine::initialize(const std::string& assets_path)
{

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
	

	m_assets_ = std::make_unique<AssetManager>(assets_path);
	if (!m_assets_)
	{
		throw std::runtime_error("ASSETS NOT LOADED! Call initialize() first!");
	}
	init_scenes();
	m_current_scene_ = m_scenes_.begin()->first;	               // set the current scene to the first one	
}

void GameEngine::init_scenes()
{
	m_scenes_["play_scene"] = std::make_shared<ScenePlay>(this , "../Configs/Level.txt");
}

void GameEngine::parse_config(const std::string& config_path)
{
	std::ifstream stream(config_path);
	std::string line;
	while (std::getline(stream, line))
	{
		std::istringstream iss(line);
		std::string type;
		iss >> type;
		if (type == "Window")
		{
			unsigned w, h, fl, fs;
			iss >> w >> h >> fl >> fs;
			m_game_config_.W = w;
			m_game_config_.H = h;
			m_game_config_.FS = fs;
			m_game_config_.FL = fl;
		}
	}
}



void GameEngine::update(float dt)
{

	if (current_scene())
	{
		current_scene()->update(dt); 
	}
}

void GameEngine::run()
{
	
	while (is_running())
	{
		float dt = m_clock_.restart().asSeconds();
		s_user_input();
		update(dt);
		s_render();
	}
}

void GameEngine::quit()
{
	m_running_ = false;
}


void GameEngine::change_scene(const std::string& scene_name)
{
	if (m_scenes_.find(scene_name) != m_scenes_.end())
	{
		m_current_scene_ = scene_name;
	}
	else
	{
		// Handle error: Scene not found
		throw std::runtime_error("Scene " + scene_name + " does not exist!");
	}
}


void GameEngine::s_user_input()
{

	while (const std::optional event = m_window_->pollEvent())
	{
		
		
		if (event->is<sf::Event::Closed>())
		{
			quit();
		}


		// screenshot
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::X))
		{
			
			sf::Texture texture(sf::Vector2u({ m_window_->getSize().x , m_window_->getSize().y }), false);
			if (texture.copyToImage().saveToFile("text.png"))
			{
				std::cout << "Screenshot saved to" << "test.png" << std::endl;
			}
		}

		if (const auto* key_event = event->getIf<sf::Event::KeyPressed>())
		{
			handle_key_event(key_event->scancode, Action::Type::START);
		}
		else if (const auto* key_event = event->getIf<sf::Event::KeyReleased>())
		{
			handle_key_event(key_event->scancode, Action::Type::END);
		}


		
		

	}

}

void GameEngine::s_render()
{
	m_window_->clear();
	if (current_scene())
	{
		current_scene()->s_render();  // Delegate to scene's render
	}
	m_window_->display();
}

std::unique_ptr<AssetManager>& GameEngine::get_assets()
{
	return m_assets_;
}

std::unique_ptr<sf::RenderWindow>& GameEngine::window()
{
	return  m_window_;
}

std::shared_ptr<Scene>& GameEngine::current_scene()
{

	if (m_scenes_.contains(m_current_scene_))
	{
		return m_scenes_[m_current_scene_];
	}
	else
	{
		// Handle error: Scene not found
		throw std::runtime_error("Scene does not exist!");
	}
}


bool GameEngine::is_running() const
{
	return m_running_ && m_window_->isOpen();
}

void GameEngine::handle_key_event(sf::Keyboard::Scan scan, Action::Type type)
{
	const auto& action_map = current_scene()->get_action_map();
	if (action_map.contains(scan))
	{
		Action action(action_map.at(scan), type);
		current_scene()->do_action(action);
	}
}


