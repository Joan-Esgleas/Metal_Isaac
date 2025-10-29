#ifndef _SCENEINT08_INCLUDE
#define _SCENEINT08_INCLUDE

#include "Scene.h"

class SceneInt08 : public Scene
{
public:
	SceneInt08();
	~SceneInt08() override;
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

