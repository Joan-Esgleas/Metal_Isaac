#ifndef _SCENEINT06_INCLUDE
#define _SCENEINT06_INCLUDE

#include "Scene.h"

class SceneInt06 : public Scene
{
public:
	SceneInt06();
	~SceneInt06() override;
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

