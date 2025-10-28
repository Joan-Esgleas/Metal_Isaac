#ifndef _SCENEINT14_INCLUDE
#define _SCENEINT14_INCLUDE

#include "Scene.h"

class SceneInt14 : public Scene
{
public:
	SceneInt14();
	~SceneInt14() override;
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

