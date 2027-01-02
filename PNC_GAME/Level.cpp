#include "Level.h"
#include "Interactable.h"
#include "Config.h"
#include "sgg/graphics.h"


static const float ICON_R = 20.0f;       // radius of the round menu icons
static const float ICON_DX = 50.0f;      // icons sit to the right of the click
static const float ICON_DY = 40.0f;      // use icon above it, look icon below it

static bool inCircle(float mx, float my, float cx, float cy, float r)
{
	return (mx - cx) * (mx - cx) + (my - cy) * (my - cy) < r * r;
}


Level::Level(const std::string& name, const std::string& background)
	:GameObject(name), m_background(background)
{
}

Level::~Level()
{
	for (GameObject* ob : m_objects)
	{
		delete ob;
	}
}

void Level::init()
{
	for (GameObject* ob : m_objects)
	{
		ob->init();
	}
}

void Level::update(float dt)
{
	graphics::MouseState ms;
	graphics::getMouseState(ms);
	float mx = graphics::windowToCanvasX((float)ms.cur_pos_x);
	float my = graphics::windowToCanvasY((float)ms.cur_pos_y);

	if (m_focus)                                   // a screen is open: only it gets input
	{
		m_focus->updateScreen(dt, mx, my, ms.button_left_pressed);
		if (!m_focus->isScreenOpen())
			m_focus = nullptr;
		return;
	}

	for (GameObject* obj : m_objects)
		obj->update(dt);

	if (m_message_timer > 0.0f)
		m_message_timer -= dt;

	if (m_menu_target)                             // the context menu for any interactable object  is open
	{
		if (ms.button_left_pressed)
		{
			if (overUseIcon(mx, my))
			{
				m_menu_target->onUse();
				if (m_menu_target->isScreenOpen())
					m_focus = m_menu_target;
			}
			else if (overLookIcon(mx, my))
			{
				showMessage(m_menu_target->getDescription());
			}
			m_menu_target = nullptr;               // any click closes the menu
		}
		return;
	}

	if (ms.button_left_pressed)                    // a click on an interactable object opens its menu
	{
		for (Interactable* it : m_interactables)
		{
			if (it->contains(mx, my))
			{
				m_menu_target = it;
				m_menu_x = mx;
				m_menu_y = my;
				break;
			}
		}
	}

}


void Level::draw()
{

	graphics::Brush br;
	br.texture = m_background;
	br.outline_opacity = 0.0f;
	graphics::drawRect(CANVAS_W / 2.0f, CANVAS_H / 2.0f, CANVAS_W, CANVAS_H, br);

	for (GameObject* ob : m_objects)
	{
		ob->draw();
	}

}

void Level::drawUI() const
{
	if (m_message_timer > 0.0f)
	{
		graphics::Brush msg;
		msg.fill_color[0] = msg.fill_color[1] = msg.fill_color[2] = 1.0f;
		graphics::drawText(100.0f, 880.0f, 40.0f, m_message, msg);
	}

	if (m_menu_target) // calls the drawMenu function only if there is a menu to draw
		drawMenu();

	if (m_focus) // calls the drawScreen funtion only if there is a screen to draw
		m_focus->drawScreen();

}


void Level::drawMenu() const
{
	graphics::MouseState ms;
	graphics::getMouseState(ms);
	float mx = graphics::windowToCanvasX((float)ms.cur_pos_x);
	float my = graphics::windowToCanvasY((float)ms.cur_pos_y);

	float x = m_menu_x + menuDirection() * ICON_DX;
	float label_x = (menuDirection() > 0.0f) ? x + 45.0f : x - 100.0f;
	float use_y = m_menu_y - ICON_DY;
	float look_y = m_menu_y + ICON_DY;

	graphics::Brush disk;
	disk.outline_opacity = 0.0f;
	disk.fill_color[0] = disk.fill_color[1] = disk.fill_color[2] = 0.1f;
	disk.fill_opacity = 0.8f;
	graphics::drawDisk(x, use_y, ICON_R, disk);
	graphics::drawDisk(x, look_y, ICON_R, disk);

	graphics::Brush icon;
	icon.outline_opacity = 0.0f;
	icon.texture = "assets/icon_use.png";
	graphics::drawRect(x, use_y, 44.0f, 44.0f, icon);
	icon.texture = "assets/icon_look.png";
	graphics::drawRect(x, look_y, 44.0f, 44.0f, icon);

	graphics::Brush txt;
	txt.fill_color[0] = txt.fill_color[1] = txt.fill_color[2] = 1.0f;
	if (overUseIcon(mx, my))
		graphics::drawText(label_x, use_y + 10.0f, 30.0f, "Use", txt);
	else if (overLookIcon(mx, my))
		graphics::drawText(label_x, look_y + 10.0f, 30.0f, "Look", txt);
}

void Level::addObject(GameObject* ob)
{
	m_objects.push_back(ob);
}

void Level::addInteractable(Interactable* obj)
{
	m_objects.push_back(obj);
	m_interactables.push_back(obj);
}

bool Level::overUseIcon(float mx, float my) const
{
	return inCircle(mx, my, m_menu_x + menuDirection() * ICON_DX, m_menu_y - ICON_DY, ICON_R);
}


bool Level::overLookIcon(float mx, float my) const
{
	return inCircle(mx, my, m_menu_x + menuDirection() * ICON_DX, m_menu_y + ICON_DY, ICON_R);
}

void Level::showMessage(const std::string& text)
{
	m_message = text;
	m_message_timer = 4.0f;
}

float Level::menuDirection() const
{
	if (m_menu_x > CANVAS_W - 170.0f)
		return -1.0f;
	return 1.0f;
}