#include "TextureManager.h"

TextureManager::TextureManager()
{
	init_textures();
}

void TextureManager::init_textures()
{


	/*
		@return float
		initialize the textures

	*/
	// Load textures and store them in the map
	m_textures_[TEXTURE_ID::BACKGROUND] = std::make_unique<sf::Texture>();
	if (!m_textures_[TEXTURE_ID::BACKGROUND]->loadFromFile("../Resources/Images/background.jpg"))
	{
		std::cerr << "Failed to load background texture" << std::endl;
	}

	m_textures_[TEXTURE_ID::PLAYER] = std::make_unique<sf::Texture>();
	if (!m_textures_[TEXTURE_ID::PLAYER]->loadFromFile("../Resources/Textures/Skeleton.png"))
	{
		std::cerr << "Failed to load Player texture\n";
	}
	
	
}

sf::Texture* TextureManager::get_texture(TEXTURE_ID texture_id)
{

	/*
		@return sf::Texture&
		return the specific texture with texture id

	*/
	return m_textures_.at(texture_id).get(); // Use .at() to avoid accidental nullptr access
}
