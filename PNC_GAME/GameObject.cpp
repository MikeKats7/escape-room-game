#include "GameObject.h"
#include "Game.h"

GameObject::GameObject(const std::string& name)
	:m_name(name)
{
	m_game = Game::getInstance();
}

void GameObject::init()
{
}


