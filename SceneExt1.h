#ifndef _SCENEEXT1_INCLUDE
#define _SCENEEXT1_INCLUDE

#include "Scene.h"
#include "Bullet.h"
#include "PickUp.h"
#include "list"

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
	void checkExitPoints();

protected:
	TileMap* map;
	UI* ui;
	Player* player;
	PickUp pickup;

	std::list<Soldier*> soldiers;
};
#endif

