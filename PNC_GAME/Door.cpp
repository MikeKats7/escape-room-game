#include "Door.h"
#include "Game.h"

Door::Door(const std::string& name, float width, float height, const std::string& key_name)
	: Interactable(name, "", width, height, height), m_key_name(key_name)
{
}

void Door::draw()
{
	//  door already painted in background
}

void Door::onUse()
{
	if (!m_locked)
	{
		m_game->showMessage("Time to get out of here.");
		return;
	}

	Inventory& inventory = m_game->getInventory();
	
	if (inventory.has(m_key_name))
	{
		inventory.remove(m_key_name);
		m_locked = false;
		m_game->showMessage("The key fits! The door is unlocked.");
	}
	else
	{
		m_game->showMessage("It's locked. I need a key.");
	}
}



