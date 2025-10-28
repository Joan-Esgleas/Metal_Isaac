#ifndef _SCENEINT17_INCLUDE
#define _SCENEINT17_INCLUDE

#include "Scene.h"

class SceneInt17 : public Scene
{
public:
	SceneInt17();
	~SceneInt17() override;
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

