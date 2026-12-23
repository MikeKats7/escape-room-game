#include "sgg/graphics.h"
#include <stdio.h>
#include <string>
#include <sgg/scancodes.h>
#include "Game.h"
#include "Config.h"

void draw()
{
	Game::getInstance()->draw();
}

void update(float dt)
{
	Game::getInstance()->update(dt / 1000.0f);
}

int main()
{
	graphics::createWindow(CANVAS_W, CANVAS_H, "Escape Room");
	graphics::setCanvasSize(CANVAS_W, CANVAS_H);
	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

	Game::getInstance()->init();

	graphics::setDrawFunction(draw);
	graphics::setUpdateFunction(update);

	graphics::setFont("FreeSans.ttf");

	graphics::startMessageLoop();


	Game::destroyInstance();
	graphics::destroyWindow();
	return 0;
}


