#include "Game.h"
#include "Level.h"
#include "Room1.h"
#include "Player.h"
#include "sgg/scancodes.h"
#include "sgg/graphics.h"
#include <iostream>



Game* Game::m_instance = nullptr;

Game::~Game()
{
    delete m_player;

    for (Level* level : m_levels)
    {
        delete level;
    }
}

void Game::init()
{
    m_player = new Player("player");
    m_player->init();

    m_levels.push_back(new Room1());
    for (Level* level : m_levels)
    {
        level->init();
    }
}

void Game::update(float dt)
{
    graphics::MouseState ms;    //temp
    graphics::getMouseState(ms);
    if (ms.button_left_pressed)
    {
        float mx = graphics::windowToCanvasX((float)ms.cur_pos_x);
        float my = graphics::windowToCanvasY((float)ms.cur_pos_y);
        std::cout << mx << ", " << my << std::endl;
    }                                                               // temp


    Level* level = m_levels[m_current_level];

    bool was_busy = level->isBusy();
    level->update(dt);

    if (!was_busy && !level->isBusy())      // the player ignores clicks used by menus and screens
        m_player->update(dt);
    else
        m_player->stop();
}

void Game::draw()
{
    Level* level = m_levels[m_current_level];
    level->draw();

    m_player->draw();
    m_inventory.draw();
    level->drawUI();
}

void Game::showMessage(const std::string& text)
{
    m_levels[m_current_level]->showMessage(text);
}

Game* Game::getInstance() {
    if (!m_instance)
        m_instance = new Game();
    return m_instance;
}

void Game::destroyInstance()
{
    delete m_instance;
    m_instance = nullptr;
}



