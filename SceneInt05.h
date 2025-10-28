#ifndef _SCENEINT05_INCLUDE
#define _SCENEINT05_INCLUDE

#include "Scene.h"

class SceneInt05 : public Scene
{
public:
	SceneInt05();
	~SceneInt05() override;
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

