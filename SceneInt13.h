#ifndef _SCENEINT13_INCLUDE
#define _SCENEINT13_INCLUDE

#include "Scene.h"

class SceneInt13 : public Scene
{
public:
	SceneInt13();
	~SceneInt13() override;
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

