#ifndef _SCENEINT17_INCLUDE
#define _SCENEINT17_INCLUDE

#include "Scene.h"

class SceneInt17 : public Scene
{
public:
	SceneInt17();
	~SceneInt17() override;
	void init(Player* player) override;
	void update(int deltaTime) override;
	void render() override;

protected:
	void createSoldiersFromMap();
	void createDogsFromMap();
	void checkExitPoints();

protected:
	TileMap* map;
	UI* ui;
	Player* player;
	Boss* boss;
	PickUp pickup;

	std::list<Soldier*> soldiers;
	std::list<Dog*> dogs;
};
#endif

