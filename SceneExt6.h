#ifndef _SCENEEXT6_INCLUDE
#define _SCENEEXT6_INCLUDE

#include "Scene.h"

class SceneExt6 : public Scene
{
public:
	SceneExt6();
	~SceneExt6() override;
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

