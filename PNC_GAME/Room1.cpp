#include "Room1.h"
#include "Safe.h"
#include "Painting.h"

Room1::Room1() : Level("room1","assets/room1.png")
{
}

void Room1::init()
{

    Safe* safe = new Safe("safe", "assets/safe_closed.png", 600.0f, 800.0f, 90.0f);
    safe->setPosition(1440.0f, 750.0f);
    safe->setDescription("Ah what was the code...  my cats birthday right?");
    addInteractable(safe);

    Painting* painting = new Painting("painting", "assets/painting.png", 1200, 750.0f, 90.0f);
    painting->setPosition(600.0f, 300.0f);
    painting->setDescription("So cute... this was taken on Nenela's 3rd birthday");
    addInteractable(painting);


	Level::init();
}
