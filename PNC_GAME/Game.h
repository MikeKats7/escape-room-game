#pragma once
#include <vector>
#include "Inventory.h"
#include <string>

class Level;
class Player;

class Game {
	
	static Game* m_instance;
	Game() {}

	Player* m_player = nullptr;
	std::vector<Level*> m_levels;
	int m_current_level = 0;
	
	Inventory m_inventory;


public:
	
	
	~Game();
	static Game* getInstance();
	static void destroyInstance();

	void init();
	void update(float dt);
	void draw();

	Inventory& getInventory() { return m_inventory; }

	void showMessage(const std::string& text);
	

		

};