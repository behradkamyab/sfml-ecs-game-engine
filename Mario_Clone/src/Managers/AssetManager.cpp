#include"AssetManager.h"

#include <fstream>
#include <iostream>


AssetManager::AssetManager(const std::string& file_path):
m_file_path_(file_path)
{
	init();
}

void AssetManager::init()
{
	std::ifstream stream(m_file_path_);
	std::string line;
	while (std::getline(stream, line))
	{
		std::istringstream iss(line);
		std::string type;

		std::string name;
		
		iss >> type;
		if (type == "Texture")
		{
			std::string path;
			iss >> name >> path;
			add_texture(name, path);
		}
		else if (type == "Animation")
		{
	
			std::string texture_name;
			size_t frame_count;
			size_t speed;
			iss >> name >> texture_name >> frame_count >> speed;

			auto animation = create_animation(name,texture_name, frame_count, speed);
			add_animation(name, animation);
		}
	}
}

std::shared_ptr<Animation> AssetManager::create_animation(const std::string& name,
														  const std::string& text_name , size_t frame_count,size_t speed)
{

	std::shared_ptr<sf::Texture>& texture = get_texture(text_name);
	auto animation = std::make_shared<Animation>(texture,frame_count,speed,name);
	return  animation;
}

void AssetManager::add_texture(const std::string& name,const std::string& path)
{
	auto texture = std::make_shared<sf::Texture>();
	if (!texture->loadFromFile("../Resources/" + path))
	{
		
		std::cout << "couldn't load the texture" << std::endl;
	}
	texture->setSmooth(true);
	m_textures_[name] = std::move(texture);

}

void AssetManager::add_animation(const std::string& name,const std::shared_ptr<Animation>& animation)
{
	m_animations_[name] = animation;
}

void AssetManager::add_font(const std::string& name, std::shared_ptr<sf::Font>& font)
{
	// Todo add font too
}

std::shared_ptr<sf::Texture>& AssetManager::get_texture(const std::string& name)
{
	return m_textures_[name];
}

std::shared_ptr<Animation>& AssetManager::get_animation(const std::string& name)
{
	return m_animations_[name];
}

std::shared_ptr<sf::Font>& AssetManager::get_font(const std::string& name)
{
	return m_fonts_[name];
}
