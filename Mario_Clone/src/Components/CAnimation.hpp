#pragma once

#include "Component.hpp"
#include "../Animation.hpp"
#include "../Animation.hpp"


class CAnimation : public Component
{
public:
    std::shared_ptr<Animation> animation;  // Non-owning pointer
    bool repeat;
	bool is_playing = true;

    CAnimation(std::shared_ptr<Animation>& anim, bool r , bool starts_playing = true)
		: animation(anim), repeat(r), is_playing(starts_playing)
    {
        if (animation)
        {
            animation->set_repeat_mode(r ? Animation::RepeatMode::Loop : Animation::RepeatMode::Once);
        }
    }

   void set_animation(const std::shared_ptr<Animation>& new_anim, const bool start_playing = true, const bool should_loop = true)
    {
       animation = new_anim;
       is_playing = start_playing;
		if (animation)
		{
            animation->set_repeat_mode(should_loop ? Animation::RepeatMode::Loop : Animation::RepeatMode::Once);
            animation->reset();
		}
    }
    
};
