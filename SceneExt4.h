#ifndef _SCENEEXT4_INCLUDE
#define _SCENEEXT4_INCLUDE

#include "Scene.h"

class SceneExt4 : public Scene
{
public:
	SceneExt4();
	~SceneExt4() override;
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

