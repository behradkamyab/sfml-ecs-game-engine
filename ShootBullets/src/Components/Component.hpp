#pragma once



/**
 * @brief  Basic component class with exists variable
 *
 * This component contains exists variable of type (`bool`) to check if the component exists or not
 */



//Todo! importantttttt add special weapon component (cool-down)

class  Component 
{
public:
	bool		exists = false;
	virtual ~Component() = default; // Makes the class polymorphic

};