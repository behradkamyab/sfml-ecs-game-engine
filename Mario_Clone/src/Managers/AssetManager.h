#pragma once
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>

#include "../Animation.hpp"

class AssetManager
{
private:
	std::string																m_file_path_;
	std::unordered_map<std::string, std::shared_ptr<sf::Texture>>			m_textures_;
	std::unordered_map<std::string, std::shared_ptr<Animation>>				m_animations_;
	std::unordered_map<std::string, std::shared_ptr<sf::Font>>				m_fonts_;

	void init();
	std::shared_ptr<Animation> create_animation(const std::string& name,
												const std::string& text_name,
												size_t frame_count, size_t speed);
public:
	AssetManager(const std::string& file_path);
	~AssetManager()= default;

	void add_texture(const std::string& name, const std::string& path);
	void add_animation(const std::string& name, const std::shared_ptr<Animation>& animation);
	void add_font(const std::string& name, std::shared_ptr<sf::Font>& font);


	std::shared_ptr<sf::Texture>& get_texture(const std::string& name);
	std::shared_ptr<Animation>& get_animation(const std::string& name);
	std::shared_ptr<sf::Font>& get_font(const std::string& name);

};

