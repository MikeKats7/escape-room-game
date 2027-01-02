#pragma once
#include "GameObject.h"
#include <vector>
#include <string>

class Interactable;


class Level : public GameObject {
protected:
	std::string m_background;
	std::vector<GameObject*> m_objects;
	std::vector<Interactable*> m_interactables;

	Interactable* m_focus = nullptr; // object whose screen is open
	Interactable* m_menu_target = nullptr; // object whose menu is open 
	float m_menu_x = 0.0f;
	float m_menu_y = 0.0f;

	std::string m_message; // text shown by "look"
	float m_message_timer = 0.0f;

	bool overUseIcon(float mx, float my) const;
	bool overLookIcon(float mx, float my) const;
	void drawMenu() const;
	float menuDirection() const;


public:
	Level(const std::string& name, const std::string& background);
	~Level();

	void init() override;
	void update(float dt) override;
	void draw() override;
	void drawUI() const;                      // message, menu and screens, drawn above the player

	void addInteractable(Interactable* obj);
	void addObject(GameObject* obj);
	void showMessage(const std::string& text);

	bool isBusy() const { return m_focus != nullptr || m_menu_target != nullptr; }

};
