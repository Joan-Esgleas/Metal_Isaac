#ifndef _SCENE_INCLUDE
#define _SCENE_INCLUDE


#include <glm/glm.hpp>
#include <vector>
#include <utility> 
#include <functional>
#include "ShaderProgram.h"
#include "TileMap.h"
#include "UI.h"
#include "Player.h"
#include "Soldier.h"
#include "Dog.h"
#include "Boss.h"
#include "Bullet.h"
#include "PickUp.h"
#include "list"

// Scene contains all the entities of our game.
// It is responsible for updating and render them.
#define MAP_W_TILES 32
#define MAP_H_TILES 24

#define SPAWN_L 1
#define SPAWN_R 29
#define SPAWN_U 1
#define SPAWN_D 21

class Scene
{

public:
	Scene();
	virtual ~Scene() = 0;

	virtual void init(Player* player) = 0;
	virtual void update(int deltaTime) = 0;
	void resize(int width, int height);
	virtual void render() = 0;

protected:
	void initShaders();


protected:
	ShaderProgram texProgram;
	float currentTime;
	glm::mat4 projection;
	glm::mat4 modelview;
};


#endif // _SCENE_INCLUDE

