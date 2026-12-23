#pragma once
#include "Interactable.h"

class Safe : public Interactable
{
	enum State { LOCKED, OPEN_WITH_KEY, OPEN_EMPTY };
	enum Result { NONE, WRONG, CORRECT};


	State m_state = LOCKED;
	std::string m_code = "150519";
	std::string m_input;

	Result m_result = NONE;
	float m_result_timer = 0.0f;

	bool m_digit_down[10] = {};
	bool m_back_down = false;

public:
	using Interactable::Interactable;

	void onUse() override;
	void updateScreen(float dt, float mx, float my, bool clicked) override;
	void drawScreen() override;

};