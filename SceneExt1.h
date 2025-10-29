#ifndef _SCENEEXT1_INCLUDE
#define _SCENEEXT1_INCLUDE

#include "Scene.h"
#include "Bullet.h"
#include "PickUp.h"
#include "list"
#include "Boss.h"

class Dog; // forward declaration

class SceneExt1 : public Scene
{
public:
	SceneExt1();
	~SceneExt1() override;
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

