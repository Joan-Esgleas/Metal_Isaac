#ifndef _SCENE_INCLUDE
#define _SCENE_INCLUDE


#include <glm/glm.hpp>
#include <vector>
#include "ShaderProgram.h"
#include "TileMap.h"
#include "Player.h"
#include "Soldier.h"
#include "Text.h"
#include "ButtonUI.h"



// Scene contains all the entities of our game.
// It is responsible for updating and render them.


class Scene
{

public:
	Scene();
	~Scene();

	void init(string levelFile, glm::ivec2 playerInitPos);
	void update(int deltaTime);
	void resize(int width, int height);
	void render();
	void changeScene(string levelFile, glm::ivec2 playerInitPos);

private:
	void initShaders();
	void createSoldiersFromMap();
	void createTextsFromMap();


private:
	TileMap* map;
	Player* player;
	std::vector<Soldier*> soldiers;
	ShaderProgram texProgram;
	float currentTime;
	glm::mat4 projection;
	glm::mat4 modelview;
	std::vector<Text*> texts;

};


#endif // _SCENE_INCLUDE

