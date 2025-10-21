

#pragma once

/*All user input will be handled within the GameEngine class, where Actions will be created and sent to the Scenes
 *to have their logic carried out
 *the scenes will then have a do_action() function which performs logic based on a specific Action object
 */


// actions will be given a name (i will create enum for them)
// actions has 2 phases: Press and Release which typically denote the start and end of action
// action will then have two main variables ENUM type start or end




class Action
{
public:
	enum class Name { NONE = 0, LEFT, UP, RIGHT, DOWN, JUMP, SHOOT, PAUSE, QUIT, COUNT };
	enum class Type { NONE = 0, START, END };
private:
	Name		m_name_ = Name::NONE;
	Type		m_type_ = Type::NONE;
public:
	Action()= default;
	Action(const Name name , const Type type):
	m_name_(name),
	m_type_(type)
	{}
	~Action() = default;


	const Name& name() const { return m_name_; }
	const Type& type() const { return m_type_; }

};