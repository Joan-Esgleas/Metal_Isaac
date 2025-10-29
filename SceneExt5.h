#ifndef _SCENEEXT5_INCLUDE
#define _SCENEEXT5_INCLUDE

#include "Scene.h"

class SceneExt5 : public Scene
{
public:
	SceneExt5();
	~SceneExt5() override;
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

