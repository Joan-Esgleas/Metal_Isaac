#ifndef _SCENEINT18_INCLUDE
#define _SCENEINT18_INCLUDE

#include "Scene.h"

class SceneInt18 : public Scene
{
public:
	SceneInt18();
	~SceneInt18() override;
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

