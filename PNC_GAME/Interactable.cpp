#include "Interactable.h"
#include "Config.h"
#include "sgg/graphics.h"
#include <cmath>

static const float CLOSE_X = 1500.0f;
static const float CLOSE_Y = 100.0f;
static const float CLOSE_SIZE = 80.0f;

Interactable::Interactable(const std::string& name, const std::string& texture, float img_w, float img_h, float height)
	: Box(name, img_w, img_h, height), m_texture(texture)
{
}

void Interactable::update(float dt)
{
}

void Interactable::draw()
{
    graphics::Brush br;
    br.texture = m_texture;
    br.outline_opacity = 0.0f;
    graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, br);
}


bool Interactable::inRect(float mx, float my, float cx, float cy, float w, float h)
{
	return std::fabs(mx - cx) < w / 2.0f && std::fabs(my - cy) < h / 2.0f;
}

void Interactable::drawButton(float cx, float cy, float w, float h, const std::string& label)
{
    graphics::Brush btn;
    btn.outline_opacity = 0.0f;
    btn.fill_color[0] = btn.fill_color[1] = btn.fill_color[2] = 0.5f;
    graphics::drawRect(cx, cy, w, h, btn);

    graphics::Brush txt;
    txt.fill_color[0] = txt.fill_color[1] = txt.fill_color[2] = 1.0f;
    graphics::drawText(cx - label.size() * 10.0f, cy + 14.0f, 40.0f, label, txt);
}

void Interactable::drawScreenBackground()
{
    graphics::Brush br;
    br.outline_opacity = 0.0f;
    br.fill_color[0] = br.fill_color[1] = br.fill_color[2] = 0.1f;
    br.fill_opacity = 0.9f;
    graphics::drawRect(CANVAS_W / 2.0f, CANVAS_H / 2.0f, CANVAS_W, CANVAS_H, br);

    drawButton(CLOSE_X, CLOSE_Y, CLOSE_SIZE, CLOSE_SIZE, "X");
}

bool Interactable::tryClose(float mx, float my)
{
    if (!inRect(mx, my, CLOSE_X, CLOSE_Y, CLOSE_SIZE, CLOSE_SIZE))
        return false;

    m_screen_open = false;
    return true;
}