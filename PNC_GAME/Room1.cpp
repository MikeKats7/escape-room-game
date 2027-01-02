#include "Room1.h"
#include "Safe.h"
#include "Painting.h"
#include "Door.h"


Room1::Room1() : Level("room1","assets/room1.png")
{
}

void Room1::init()
{

    Safe* safe = new Safe("safe", "assets/safe_closed.png", 600.0f, 800.0f, 90.0f);
    safe->setPosition(1440.0f, 750.0f);
    safe->setDescription("Ah what was the code...  my cats birthday right?");
    addInteractable(safe);

    Painting* painting = new Painting("painting", "assets/painting_small.png", 119.0f, 160.0f, 120.0f);
    painting->setPosition(1200.0f, 585.0f);
    painting->setDescription("So cute... this was taken on Nenela's 3rd birthday");
    addInteractable(painting);

    Door* door = new Door("door", 110.0f, 496.0f, "room1_key");
    door->setPosition(1608.0f, 561.0f);
    door->setDescription("Mom locked it from the outside.");
    addInteractable(door);


	Level::init();
}
