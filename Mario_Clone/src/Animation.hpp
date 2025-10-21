#pragma once
#include <SFML/Graphics/Sprite.hpp>




// every entity that has sprite has animation (even if they don't have multiple frames)
class Animation
{
public:
	// some animations need to be loop over and over again some animations need to be destroyed once the animation is done
	enum class RepeatMode { Loop, Once };

	

private:
	struct TextureConfig { float FW, FH ; }	m_texture_config_;
	std::shared_ptr<sf::Sprite>							m_sprite_;
	size_t												m_frame_count_ = 1;
	size_t												m_game_frame_ = 0;
	size_t												m_current_frame_ = 0;
	size_t												m_speed_ = 0;
	sf::Vector2f										m_size_;
	std::string											m_name_;
	RepeatMode											m_repeat_mode_ = RepeatMode::Loop;
	bool												m_has_ended_= false;



	// updates the sprite texture to show the current frame
	void update_sprite_rect()
	{

		int left =  static_cast<int>(m_current_frame_  * m_texture_config_.FW);
		int top = 0;


		sf::IntRect rect(
			sf::Vector2i(left , top),
			{ static_cast<int>(m_texture_config_.FW),
			 static_cast< int >( m_texture_config_.FH ) }
		);
		m_sprite_->setTextureRect(rect);
	}
public:

	Animation(const std::shared_ptr<sf::Texture>& texture,
			  size_t frame_count , size_t speed,
			  const std::string& name ,
			  RepeatMode repeat_mode = RepeatMode::Loop
			  ):

		m_frame_count_(frame_count),
		m_speed_(speed),
		m_name_(name),
		m_repeat_mode_(repeat_mode)
	{

		m_texture_config_.FW =static_cast<float>( texture->getSize().x / m_frame_count_);
		m_texture_config_.FH =static_cast<float> (texture->getSize().y);
		
		m_size_ = sf::Vector2f(m_texture_config_.FW, m_texture_config_.FH);
		m_sprite_ = std::make_shared<sf::Sprite>(*texture);
		// Set origin to center of the current frame rectangle
		m_sprite_->setOrigin({ m_texture_config_.FW / 2.f, m_texture_config_.FH / 2.f });

		// set initial texture rect
		update_sprite_rect();

	}
	~Animation() = default;

	// updates the animation show the animation
	// animation loops when it reaches the end
	void update()
	{
		if (m_has_ended_ || m_speed_ == 0) return;
		m_game_frame_++;

		// Calculate which logical frame we should be on
		size_t sequence_position = m_game_frame_ / m_speed_;
		size_t calculated_frame;

		if (m_repeat_mode_ == RepeatMode::Loop)
		{
			// Wrap around using modulo for looping animations
			calculated_frame = sequence_position % m_frame_count_;
		}
		else // RepeatMode::Once
		{
			if (sequence_position >= m_frame_count_)
			{
				// Animation complete - stay on last frame
				m_has_ended_ = true;
				calculated_frame = m_frame_count_ - 1;
			}
			else
			{
				// Normal progression
				calculated_frame = sequence_position % m_frame_count_;
			}
		}
		// Only update if frame changed (optimization)
		if (calculated_frame != m_current_frame_)
		{
			m_current_frame_ = calculated_frame;
			update_sprite_rect();
		}
		
		
	}


	void reset()
	{
		m_game_frame_ = 0;
		m_current_frame_ = 0;
		m_has_ended_ = false;
		update_sprite_rect();
	}

	bool has_ended() const
	{
		return m_has_ended_;
	}
	const std::string& get_name() const { return m_name_; }

	const sf::Vector2f& get_size() const { return m_size_; }

	const std::shared_ptr<sf::Sprite>& get_sprite() const { return m_sprite_; }

	RepeatMode get_repeat_mode() const { return m_repeat_mode_; }
	void set_repeat_mode(RepeatMode mode) { m_repeat_mode_ = mode; }

	
};