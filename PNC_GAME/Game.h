#pragma once
#include <vector>


class Level;
class Player;

class Game {
	
	static Game* m_instance;
	Game() {}

	Player* m_player = nullptr;
	std::vector<Level*> m_levels;
	int m_current_level = 0;
	
public:
	
	
	~Game();
	static Game* getInstance();
	static void destroyInstance();

	void init();
	void update(float dt);
	void draw();
	

		

};