#ifndef _SCENEINT09_INCLUDE
#define _SCENEINT09_INCLUDE

#include "Scene.h"

class SceneInt09 : public Scene
{
public:
	SceneInt09();
	~SceneInt09() override;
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

