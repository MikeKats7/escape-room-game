#include "Painting.h"
#include "Config.h"
#include "sgg/graphics.h"

static const float FLIP_X = 1500.0f;
static const float FLIP_Y = 471.0f;
static const float FLIP_W = 160.0f;
static const float FLIP_H = 80.0f;


void Painting::onUse()
{
	m_screen_open = true;
	m_showing_back = false;  // starts showing the front
}

void Painting::updateScreen(float dt, float mx, float my, bool clicked)
{
	if (!clicked)
		return;

	if (tryClose(mx, my))
		return;

	if (inRect(mx, my, FLIP_X, FLIP_Y, FLIP_W, FLIP_H))
		m_showing_back = !m_showing_back;

}
void Painting::drawScreen()
{
	drawScreenBackground();


	float big_h = 800.0f; 
	float big_w = big_h * m_width / m_height; //same proportions as small version of painting
	graphics::Brush pic;
	pic.outline_opacity = 0.0f;
	pic.texture = m_showing_back ? "assets/painting_flipped.png" : "assets/painting.png";

	//draws bigger version of the painting in the middle of the screen to simulate (inspect)
	graphics::drawRect(CANVAS_W / 2.0f, CANVAS_H / 2.0f, big_w, big_h, pic); 

	drawButton(FLIP_X, FLIP_Y, FLIP_W, FLIP_H, "Flip");



}
