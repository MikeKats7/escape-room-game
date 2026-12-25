#pragma once
#include "Box.h"
#include <vector>
#include <string>

class Player : public Box{

	float m_target_x = 0.0f;

	std::vector<std::string> m_walk_frames;   
	int m_frame = 0;                          
	float m_anim_distance = 0.0f;
	bool m_moving = false;
	bool m_facing_left = false;

public:

	Player(const std::string& name);

	void init() override;
	void update(float dt) override;
	void draw() override;
	void stop();                              // cancels walking (a menu or screen opened)
};