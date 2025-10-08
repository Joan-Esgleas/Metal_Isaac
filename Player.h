#ifndef _PLAYER_INCLUDE
#define _PLAYER_INCLUDE


#include "Sprite.h"
#include "TileMap.h"

#define PLAYER_SPRITE_SIZE_X 32
#define PLAYER_SPRITE_SIZE_Y 32

#define PLAYER_COLISION_SIZE_X 32
#define PLAYER_COLISION_SIZE_Y 32

#define PLAYER_SPEED 4


// Player is basically a Sprite that represents the player. As such it has
// all properties it needs to track its movement, jumping, and collisions.


class Player
{

public:
	void init(const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram);
	void update(int deltaTime);
	void render(glm::mat4 modelview);

	void setTileMap(TileMap* tileMap);
	void setPosition(const glm::vec2& pos);
	glm::ivec2 GetPosition() { return posPlayer; }

private:
	bool bJumping;
	glm::ivec2 tileMapDispl, posPlayer;
	int jumpAngle, startY;
	Texture spritesheet;
	Sprite* sprite;
	TileMap* map;
};


#endif // _PLAYER_INCLUDE


