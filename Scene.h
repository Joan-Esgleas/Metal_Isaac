#ifndef _SCENE_INCLUDE
#define _SCENE_INCLUDE


#include <glm/glm.hpp>
#include <vector>
#include "ShaderProgram.h"
#include "TileMap.h"
#include "Player.h"
#include "Soldier.h"



// Scene contains all the entities of our game.
// It is responsible for updating and render them.


class Scene
{

public:
	Scene();
	~Scene();

	void init();
	void update(int deltaTime);
	void resize(int width, int height);
	void render();

private:
	void initShaders();
	void createSoldiersFromMap();

private:
	TileMap* map;
	Player* player;
	std::vector<Soldier*> soldiers;
	ShaderProgram texProgram;
	float currentTime;
	glm::mat4 projection;
	glm::mat4 modelview;
};


#endif // _SCENE_INCLUDE

