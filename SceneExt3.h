#ifndef _SCENEEXT3_INCLUDE
#define _SCENEEXT3_INCLUDE

#include "Scene.h"

class SceneExt3 : public Scene
{
public:
	SceneExt3();
	~SceneExt3() override;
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

