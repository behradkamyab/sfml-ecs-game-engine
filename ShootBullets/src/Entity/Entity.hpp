#pragma once

#include<SFML/Graphics.hpp>

class EntityManager;

/// <summary>
/// Entity class - Pure data containing only an ID and metadata.
/// Components are attached separately in an ECS architecture.
/// </summary>



class Entity
{
	//TOdo  make entity manager a friend class so the only place where entities can be created is in entity manager
	
private:
	friend class EntityManager;


	bool			 m_active_ = true;
	size_t			 m_id_ = 0;			 // entity id
	std::string		 m_tag_ = "default"; // type of entity


	
public:

	Entity(const size_t& entity_id, const std::string& tag) : // making ctor private so that entity won't be created elsewhere 
		m_id_(entity_id),
		m_tag_(tag)
	{
	}


	bool is_active()  const
	{
		return m_active_;
	}


	void destroy()
	{
		m_active_ = false;
	}



	size_t get_id() const
	{
		return m_id_;
	}


	const std::string& get_tag() const
	{
		return m_tag_;
	}

	bool operator==(const Entity& other) const { return m_id_ == other.m_id_; } // operator overload for checking if the id are the same or not
	bool operator!=(const Entity& other) const { return m_id_ != other.m_id_; }
};

