#pragma once
#include "GameObject.h"

class Box : public GameObject {

protected:

	float m_width;
	float m_height;

public:
	Box(const std::string& name, float img_w, float img_h, float height);
	
	bool contains(float x, float y) const;	// is the point inside the box? 
	bool intersect(const Box& other) const;	// do two boxes overlap?
};