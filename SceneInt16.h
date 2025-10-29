#ifndef _SCENEINT16_INCLUDE
#define _SCENEINT16_INCLUDE

#include "Scene.h"

class SceneInt16 : public Scene
{
public:
	SceneInt16();
	~SceneInt16() override;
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

