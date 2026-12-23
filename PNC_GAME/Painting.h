#pragma once
#include "Interactable.h"


class Painting : public Interactable
{
	bool m_showing_back = false;

public:
	using Interactable::Interactable;

	void onUse() override;
	void updateScreen(float dt, float mx, float my, bool clicked) override;
	void drawScreen() override;

};