#pragma once
#include "Box.h"

class Interactable : public Box
{
protected: 
	std::string m_texture;
	std::string m_description = "...";
	bool m_screen_open = false;


	static bool inRect(float mx, float my, float cx, float cy, float w, float h);
	static void drawButton(float cx, float cy, float w, float h, const std::string& label);
	static void drawScreenBackground();       // dark overlay + X button
	bool tryClose(float mx, float my);        // closes the screen if X was clicked

public:
    Interactable(const std::string& name, const std::string& texture,
        float img_w, float img_h, float height);

    void update(float dt) override;
    void draw() override;

    virtual void onUse() {}                                           // "use" from the menu
    virtual void updateScreen(float dt, float mx, float my, bool clicked) {}    // input while its screen is open
    virtual void drawScreen() {}                                      // what the screen looks like when clicked

    bool isScreenOpen() const { return m_screen_open; }
    const std::string& getDescription() const { return m_description; }
    void setDescription(const std::string& d) { m_description = d; }

};