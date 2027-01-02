#include "Safe.h"
#include "sgg/graphics.h"
#include "Config.h"
#include "Game.h"


static const std::string HINT = "* Use keyboard to type in the passcode";

static const graphics::scancode_t DIGIT_KEYS[10] = {
	graphics::SCANCODE_0, graphics::SCANCODE_1, graphics::SCANCODE_2,
	graphics::SCANCODE_3, graphics::SCANCODE_4, graphics::SCANCODE_5,
	graphics::SCANCODE_6, graphics::SCANCODE_7, graphics::SCANCODE_8,
	graphics::SCANCODE_9
};

static const float SLOT_SPACING = 130.0f;      // distance between the lines
static const float SLOT_WIDTH = 90.0f;         // length of each line
static const float LINE_Y = CANVAS_H / 2.0f;
static const float MESSAGE_TIME = 1.5f;        // seconds the message stays on screen



static bool keyPressed(graphics::scancode_t key, bool& was_down)
{
	bool down = graphics::getKeyState(key);
	bool pressed = down && !was_down;
	was_down = down;
	return pressed;
}


static float slotX(int i, int count)
{
	return CANVAS_W / 2.0f + (i - (count - 1) / 2.0f) * SLOT_SPACING;
}


void Safe::onUse()
{
	if (m_state == LOCKED)
	{
		m_screen_open = true;
		m_input.clear();
		m_result = NONE;
	}
	else if (m_state == OPEN_WITH_KEY)
	{
		m_state = OPEN_EMPTY;
		m_texture = "assets/safe_open_empty.png";
        m_game->getInventory().add("room1_key", "assets/room1_key.png", 140.0f, 100.0f);
        m_game->showMessage("There it is! Now i can leave this room.");
	}
    else
    {
        m_game->showMessage("Safe is empty.");

    }
}

void Safe::updateScreen(float dt, float mx, float my, bool clicked)
{
    int digit = -1;
    for (int d = 0; d < 10; d++)
    {
        if (keyPressed(DIGIT_KEYS[d], m_digit_down[d]))
            digit = d;
    }
    bool backspace = keyPressed(graphics::SCANCODE_BACKSPACE, m_back_down);

    if (clicked && tryClose(mx, my))
        return;

    if (m_result != NONE)                      // if a message is showing, ignores typing
    {
        m_result_timer -= dt;
        if (m_result_timer <= 0.0f)
        {
            if (m_result == CORRECT)
                m_screen_open = false;
            m_result = NONE;
            m_input.clear();                   // after a wrong code, start again
        }
        return;
    }

    if (digit >= 0)
        m_input += (char)('0' + digit);
    else if (backspace && !m_input.empty())
        m_input.pop_back();

    if (m_input.size() == m_code.size())
    {
        m_result = (m_input == m_code) ? CORRECT : WRONG;
        m_result_timer = MESSAGE_TIME;

        if (m_result == CORRECT)
        {
            m_state = OPEN_WITH_KEY;
            m_texture = "assets/safe_open_key.png";
        }
    }
}

void Safe::drawScreen()
{
    drawScreenBackground();

    //Draws the hint for the user to follow
    graphics::Brush gray;
    gray.fill_color[0] = gray.fill_color[1] = gray.fill_color[2] = 0.6f;
    graphics::drawText(CANVAS_W / 2.0f - HINT.size() * 9.0f, 120.0f, 36.0f, HINT, gray);



    int count = (int)m_code.size();

    graphics::Brush white;
    white.outline_opacity = 0.0f;
    white.fill_color[0] = white.fill_color[1] = white.fill_color[2] = 1.0f;

    for (int i = 0; i < count; i++)
    {
        float x = slotX(i, count);
        graphics::drawRect(x, LINE_Y, SLOT_WIDTH, 6.0f, white);          // the line

        if (i < (int)m_input.size())                                      // the digit above it
            graphics::drawText(x - 20.0f, LINE_Y - 20.0f, 80.0f, std::string(1, m_input[i]), white);
    }

    if (m_result != NONE)
    {
        bool ok = (m_result == CORRECT);
        std::string msg = ok ? "Unlocked" : "Wrong Passcode";

        graphics::Brush color;
        color.fill_color[0] = ok ? 0.2f : 1.0f;
        color.fill_color[1] = ok ? 1.0f : 0.2f;
        color.fill_color[2] = 0.2f;
        graphics::drawText(CANVAS_W / 2.0f - msg.size() * 12.5f, LINE_Y + 100.0f, 50.0f, msg, color);
    }
}