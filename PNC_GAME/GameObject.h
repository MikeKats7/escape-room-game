#pragma once
#include <string>

class Game;

class GameObject {
protected:
	std::string m_name;
	float m_pos_x = 0.0f;
	float m_pos_y = 0.0f;
	Game* m_game = nullptr;
	
public:
	GameObject(const std::string& name);
	virtual ~GameObject() = default;
	virtual void init();
	virtual void update(float dt) = 0 ;
	virtual void draw() = 0 ;

	void setPosition(float x, float y) { m_pos_x = x; m_pos_y = y; }
	
};