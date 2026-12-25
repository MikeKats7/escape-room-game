#include "Box.h"
#include "cmath"


Box::Box(const std::string& name, float img_w, float img_h, float height) 
	: GameObject(name), m_width( height * img_w / img_h), m_height(height)
{
}

bool Box::intersect(const Box& other) const
{
	float dx = std::fabs(m_pos_x - other.m_pos_x);
	float dy = std::fabs(m_pos_y - other.m_pos_y);
	return dx < (m_width + other.m_width) / 2.0f
		&& dy < (m_height + other.m_height) / 2.0f;
}

bool Box::contains(float x, float y) const
{
	return std::fabs(x - m_pos_x) < m_width / 2.0f
		&& std::fabs(y - m_pos_y) < m_height / 2.0f;
}