#ifndef _SOLDIER_INCLUDE
#define _SOLDIER_INCLUDE


#include "Sprite.h"
#include "TileMap.h"
#include "Player.h"

#define SOLDIER_SPRITE_SIZE_X 32
#define SOLDIER_SPRITE_SIZE_Y 32

#define SOLDIER_COLISION_SIZE_X 32
#define SOLDIER_COLISION_SIZE_Y 32

#define SOLDIER_SPEED 3
#define SOLDIER_CHANGE_DIRECTION_DELAY 200

enum Direction { LEFT, RIGHT, UP, DOWN, NONE};

class Soldier
{

public:
	void init(const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram, Player& player);
	void update(int deltaTime);
	void render(glm::mat4 modelview);

	void setTileMap(TileMap* tileMap);
	void setPosition(const glm::vec2& pos);

private:
	bool check_colision_player_left();
	bool check_colision_player_right();
	bool check_colision_player_up();
	bool check_colision_player_down();
	bool check_colision_player();

	void move();
	void updateTimers(int delta_time);
	void moveTowardsPlayer();

	bool bJumping;
	glm::ivec2 tileMapDispl, posSoldier;
	int jumpAngle, startY;
	Texture spritesheet;
	Sprite* sprite;
	TileMap* map;
	Player* player;
	int changeDirectionTimer;
	Direction lastDirection;
	Direction currentDirection;
};


#endif // _PLAYER_INCLUDE


