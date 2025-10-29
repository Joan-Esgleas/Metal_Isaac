#ifndef _SCENEEXT2_INCLUDE
#define _SCENEEXT2_INCLUDE

#include "Scene.h"

class SceneExt2 : public Scene
{
public:
	SceneExt2();
	~SceneExt2() override;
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

