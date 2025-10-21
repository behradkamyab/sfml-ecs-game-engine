#include "DeltaTime.h"

DeltaTime::DeltaTime() :
	m_clock_(),
	m_dt_()
{
}

const float& DeltaTime::get_dt()
{

	/*
		@return float
		Calculate the delta time for each frame and restart it and store it as seconds float

	*/
	m_dt_ = m_clock_.restart().asSeconds();
	return m_dt_;
}
