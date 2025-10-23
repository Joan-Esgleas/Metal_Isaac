#ifndef _SCENELVL1_INCLUDE
#define _SCENELVL1_INCLUDE

#include "Scene.h"
#include "Bullet.h"
#include "PickUp.h"
#include "list"

class SceneLVL1 : public Scene
{
public:
	SceneLVL1();
	~SceneLVL1() override;
	void init(Player* player) override;
	void update(int deltaTime) override;
	void render() override;

protected:
	void createSoldiersFromMap();

protected:
	TileMap* map;
	UI* ui;
	Player* player;
	PickUp pickup;

	std::list<Soldier*> soldiers;
};
#endif

