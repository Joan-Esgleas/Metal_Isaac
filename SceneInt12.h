#ifndef _SCENEINT12_INCLUDE
#define _SCENEINT12_INCLUDE

#include "Scene.h"

class SceneInt12 : public Scene
{
public:
	SceneInt12();
	~SceneInt12() override;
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
	std::vector<Soldier*> soldiers;
};
#endif

