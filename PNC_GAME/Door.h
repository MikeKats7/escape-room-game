#pragma once
#include "Interactable.h"


class Door : public Interactable
{
	std::string m_key_name;
	bool m_locked = true;

public:
	Door(const std::string& name, float width, float height, const std::string& key_name);

	void draw() override;
	void onUse() override;
};