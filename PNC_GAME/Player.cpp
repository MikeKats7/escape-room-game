#include "Player.h"
#include "sgg/graphics.h"
#include "sgg/scancodes.h"
#include "Config.h"
#include <algorithm>
#include <cmath>

static const float EDGE_MARGIN = 60.0f;   // how close to the screen edges the player can walk


Player::Player(const std::string& name) : Box(name,1053.0f, 600.0f, 380.0f)
{
}

void Player:: init()
{

	setPosition(835.0f, 630.0f);
	m_target_x = m_pos_x;

	for (int i = 1; i <= 36; i += 3)
		m_walk_frames.push_back("assets/player_walk" + std::to_string(i) + ".png");
}

void Player::update(float dt)
{
	
	float old_x = m_pos_x;


	const float speed = 300.0f;
	graphics::MouseState ms;
	graphics::getMouseState(ms);
	

	if (ms.button_left_pressed)
	{
		m_target_x = graphics::windowToCanvasX(ms.cur_pos_x);
	}

	// Now, if not close, move towards that point with a 
	// fixed velocity in each frame, until there.
	if (std::fabs(m_target_x - m_pos_x) > 5.0f )
	{
		float dir = (m_target_x - m_pos_x) / fabs(m_target_x - m_pos_x);
		m_pos_x += dt * dir * speed;
	}

	// Also control movement by keyboard.
	// We need to move the "target" point along, to avoid
	// "dragging" the player pack to its old posititon
	if (graphics::getKeyState(graphics::SCANCODE_A))
	{
		m_pos_x -= dt * speed;
		m_target_x = m_pos_x;
	}
	if (graphics::getKeyState(graphics::SCANCODE_D))
	{
		m_pos_x += dt * speed;
		m_target_x = m_pos_x;
	}


	m_pos_x = std::clamp(m_pos_x, EDGE_MARGIN, CANVAS_W - EDGE_MARGIN);

	float moved = fabs(m_pos_x - old_x);
	m_moving = (moved > 0.0f);

	if (m_moving)
	{
		m_facing_left = (m_pos_x < old_x);

		m_anim_distance += moved;
		while (m_anim_distance >= 20.0f)
		{
			m_anim_distance -= 20.0f;
			m_frame = (m_frame + 1) % m_walk_frames.size();
		}
	}
	else
	{
		m_frame = 0;
		m_anim_distance = 0.0f;
	}

}

void Player::stop()
{
	m_target_x = m_pos_x;
	m_moving = false;
}

void Player::draw()
{
	static bool loaded = false;
	if (!loaded)
	{
		graphics::Brush tmp;
		for (const std::string& f : m_walk_frames)
		{
			tmp.texture = f;
			graphics::drawRect(-1000.0f, -1000.0f, 10.0f, 10.0f, tmp);   // off-screen
		}
		loaded = true;
	}


	graphics::Brush br;
	br.outline_opacity = 0.0f;


	if (m_facing_left)
		graphics::setScale(-1.0f, 1.0f); //mirrors the image

	if (m_moving)
	{
		br.texture = m_walk_frames[m_frame];
		graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, br);
	}
	else
	{
		float still_h = 380.0f;                         
		float still_w = still_h * 852.0f / 1217.0f;      
		float feet_y = m_pos_y + m_height / 2.0f;        

		br.texture = "assets/player.png";
		graphics::drawRect(m_pos_x, feet_y - still_h / 2.0f, still_w, still_h, br);
	}
	graphics::resetPose(); // resets the Scale so other objects are not mirrored as well

}