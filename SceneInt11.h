#ifndef _SCENEINT11_INCLUDE
#define _SCENEINT11_INCLUDE

#include "Scene.h"

class SceneInt11 : public Scene
{
public:
	SceneInt11();
	~SceneInt11() override;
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

