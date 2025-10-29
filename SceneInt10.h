#ifndef _SCENEINT10_INCLUDE
#define _SCENEINT10_INCLUDE

#include "Scene.h"

class SceneInt10 : public Scene
{
public:
	SceneInt10();
	~SceneInt10() override;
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

