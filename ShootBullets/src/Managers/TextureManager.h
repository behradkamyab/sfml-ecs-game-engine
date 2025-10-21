#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <iostream>

/// <summary>
/// Texture Manager: Loads and provides textures by ID.
/// </summary>

enum class TEXTURE_ID
{
	BACKGROUND,
	ENTITY,
	PLAYER
};

class TextureManager
{
private:
	std::map<TEXTURE_ID, std::unique_ptr<sf::Texture>> m_textures_;

	void init_textures(); // Initializes textures

public:
	TextureManager();
	~TextureManager() = default;

	sf::Texture* get_texture(TEXTURE_ID texture_id);
};
