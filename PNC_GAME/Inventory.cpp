#include "Inventory.h"
#include "sgg/graphics.h"
#include <algorithm>

static const int SLOT_COUNT = 5;
static const float SLOT_X = 1202.0f;        // center of the first slot
static const float SLOT_Y = 874.0f;
static const float SLOT_SIZE = 96.0f;
static const float SLOT_SPACING = 100.0f;   // distance between slot centers
static const float ITEM_SIZE = 66.0f;       // longest side of an item's image



void Inventory::add(const std::string& name, const std::string& texture, float img_w, float img_h)
{

	float scale = ITEM_SIZE / std::max(img_w, img_h);

		Item item;
		item.name = name;
		item.texture = texture;
		item.width = img_w * scale;
		item.height = img_h * scale;
		m_items.push_back(item);

}

bool Inventory::has(const std::string& name) const
{
	for (const Item& item : m_items)
	{
		if (item.name == name)
		{
			return true;
		}
	}
	return false;
}

void Inventory::remove(const std::string name)
{
	for (size_t i = 0; i < m_items.size(); i++)
	{
		if (m_items[i].name == name)
		{
			m_items.erase(m_items.begin() + i);
			return;
		}
	}
}

void Inventory::draw() const
{
	graphics::Brush br;
	br.outline_opacity = 0.0f;

	for (int i = 0; i < SLOT_COUNT; i++) // Draws each inventory slot
	{
		float x = SLOT_X + i * SLOT_SPACING;

		br.texture = "assets/inventory_slot.png";
		graphics::drawRect(x, SLOT_Y, SLOT_SIZE, SLOT_SIZE, br);

		if (i < (int)m_items.size())              // If there is an item in this slot it also draws it
		{
			br.texture = m_items[i].texture;
			graphics::drawRect(x, SLOT_Y, m_items[i].width, m_items[i].height, br);
		}
	}
}
