#ifndef _SCENEINT15_INCLUDE
#define _SCENEINT15_INCLUDE

#include "Scene.h"

class SceneInt15 : public Scene
{
public:
	SceneInt15();
	~SceneInt15() override;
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

