#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Soldier.h"
#include "Game.h"


#define JUMP_ANGLE_STEP 4
#define JUMP_HEIGHT 96
#define FALL_STEP 4


enum SoldierAnims
{
	STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN,
	MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
	PUNCH_LEFT, PUNCH_RIGHT, PUNCH_UP, PUNCH_DOWN
};


void Soldier::init(const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram, Player& player)
{
	bJumping = false;
	this->player = &player;
	spritesheet.loadFromFile("images/mySolidSnake2.png", TEXTURE_PIXEL_FORMAT_RGBA);
	sprite = Sprite::createSprite(glm::ivec2(SOLDIER_SPRITE_SIZE_X, SOLDIER_SPRITE_SIZE_Y), glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
	sprite->setNumberAnimations(12);

	sprite->setAnimationSpeed(STAND_LEFT, 8);
	sprite->addKeyframe(STAND_LEFT, glm::vec2(0.f, 0.f));

	sprite->setAnimationSpeed(STAND_RIGHT, 8);
	sprite->addKeyframe(STAND_RIGHT, glm::vec2(0.25f, 0.f));

	sprite->setAnimationSpeed(STAND_UP, 8);
	sprite->addKeyframe(STAND_UP, glm::vec2(0.75f, 0.f));

	sprite->setAnimationSpeed(STAND_DOWN, 8);
	sprite->addKeyframe(STAND_DOWN, glm::vec2(0.5f, 0.f));

	sprite->setAnimationSpeed(MOVE_LEFT, 8);
	//sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f, 0.f));
	sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f, 0.25f));
	sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f, 0.5f));

	sprite->setAnimationSpeed(MOVE_RIGHT, 8);
	//sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25, 0.f));
	sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25, 0.25f));
	sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25, 0.5f));

	sprite->setAnimationSpeed(MOVE_UP, 8);
	//sprite->addKeyframe(MOVE_UP, glm::vec2(0.f, 0.f));
	sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f, 0.25f));
	sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f, 0.5f));

	sprite->setAnimationSpeed(MOVE_DOWN, 8);
	//sprite->addKeyframe(MOVE_DOWN, glm::vec2(0.25, 0.f));
	sprite->addKeyframe(MOVE_DOWN, glm::vec2(0.5, 0.25f));
	sprite->addKeyframe(MOVE_DOWN, glm::vec2(0.5, 0.5f));

	sprite->setAnimationSpeed(PUNCH_LEFT, 8);
	sprite->addKeyframe(PUNCH_LEFT, glm::vec2(0.f, 0.75f));

	sprite->setAnimationSpeed(PUNCH_RIGHT, 8);
	sprite->addKeyframe(PUNCH_RIGHT, glm::vec2(0.25f, 0.75f));

	sprite->setAnimationSpeed(PUNCH_UP, 8);
	sprite->addKeyframe(PUNCH_UP, glm::vec2(0.75f, 0.75f));

	sprite->setAnimationSpeed(PUNCH_DOWN, 8);
	sprite->addKeyframe(PUNCH_DOWN, glm::vec2(0.5f, 0.75f));

	sprite->changeAnimation(0);
	tileMapDispl = tileMapPos;
	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posSoldier.x), float(tileMapDispl.y + posSoldier.y)));

	lastDirection = NONE;
	changeDirectionTimer = 0;
}

bool Soldier::check_colision_player_left() {
	glm::ivec2 playerPos = player->GetPosition();

	if (posSoldier.x <= playerPos.x + PLAYER_COLISION_SIZE_X &&
		posSoldier.x + SOLDIER_COLISION_SIZE_X >= playerPos.x &&
		posSoldier.y <= playerPos.y + PLAYER_COLISION_SIZE_Y &&
		posSoldier.y + SOLDIER_COLISION_SIZE_Y >= playerPos.y)
	{
		std::cout << "COLISION LEFT WITH PLAYER" << std::endl;
		return true;
	}

	return false;
}

bool Soldier::check_colision_player_right() {
	glm::ivec2 playerPos = player->GetPosition();

	if (posSoldier.x <= playerPos.x + PLAYER_COLISION_SIZE_X &&
		posSoldier.x + SOLDIER_COLISION_SIZE_X >= playerPos.x &&
		posSoldier.y <= playerPos.y + PLAYER_COLISION_SIZE_Y &&
		posSoldier.y + SOLDIER_COLISION_SIZE_Y >= playerPos.y)
	{
		std::cout << "COLISION RIGHT WITH PLAYER" << std::endl;
		return true;
	}

	return false;
}

bool Soldier::check_colision_player_up() {
	glm::ivec2 playerPos = player->GetPosition();

	if (posSoldier.x <= playerPos.x + PLAYER_COLISION_SIZE_X &&
		posSoldier.x + SOLDIER_COLISION_SIZE_X >= playerPos.x &&
		posSoldier.y <= playerPos.y + PLAYER_COLISION_SIZE_Y &&
		posSoldier.y + SOLDIER_COLISION_SIZE_Y >= playerPos.y)
	{
		std::cout << "COLISION UP WITH PLAYER" << std::endl;
		return true;
	}

	return false;
}

bool Soldier::check_colision_player_down() {
	glm::ivec2 playerPos = player->GetPosition();

	if (posSoldier.x <= playerPos.x + PLAYER_COLISION_SIZE_X &&
		posSoldier.x + SOLDIER_COLISION_SIZE_X >= playerPos.x &&
		posSoldier.y <= playerPos.y + PLAYER_COLISION_SIZE_Y &&
		posSoldier.y + SOLDIER_COLISION_SIZE_Y >= playerPos.y)
	{
		std::cout << "COLISION DOWN WITH PLAYER" << std::endl;
		return true;
	}

	return false;
}

void Soldier::move(Direction dir) {
	if (dir == LEFT)
	{
		std::cout << "MOVING LEFT" << std::endl;
		if (sprite->animation() != MOVE_LEFT)
			sprite->changeAnimation(MOVE_LEFT);
		posSoldier.x -= SOLDIER_SPEED;
		check_colision_player_left();
		if (map->collisionMoveLeft(posSoldier, glm::ivec2(SOLDIER_COLISION_SIZE_X, SOLDIER_COLISION_SIZE_Y)))
		{
			posSoldier.x += SOLDIER_SPEED;
			sprite->changeAnimation(STAND_LEFT);
		}
	}
	else if (dir == RIGHT)
	{
		std::cout << "MOVING RIGHT" << std::endl;
		if (sprite->animation() != MOVE_RIGHT)
			sprite->changeAnimation(MOVE_RIGHT);
		posSoldier.x += SOLDIER_SPEED;
		check_colision_player_right();
		if (map->collisionMoveRight(posSoldier, glm::ivec2(SOLDIER_COLISION_SIZE_X, SOLDIER_COLISION_SIZE_Y)))
		{
			posSoldier.x -= SOLDIER_SPEED;
			sprite->changeAnimation(STAND_RIGHT);
		}
	}
	else if (dir == UP)
	{
		std::cout << "MOVING UP" << std::endl;
		if (sprite->animation() != MOVE_UP)
			sprite->changeAnimation(MOVE_UP);
		posSoldier.y -= SOLDIER_SPEED;
		check_colision_player_up();
		if (map->collisionMoveUp(posSoldier, glm::ivec2(SOLDIER_COLISION_SIZE_X, SOLDIER_COLISION_SIZE_Y)))
		{
			posSoldier.y += SOLDIER_SPEED;
			sprite->changeAnimation(STAND_UP);
		}
	}
	else if (dir == DOWN)
	{
		std::cout << "MOVING DOWN" << std::endl;
		if (sprite->animation() != MOVE_DOWN)
			sprite->changeAnimation(MOVE_DOWN);
		posSoldier.y += SOLDIER_SPEED;
		check_colision_player_down();
		if (map->collisionMoveDown(posSoldier, glm::ivec2(SOLDIER_COLISION_SIZE_X, SOLDIER_COLISION_SIZE_Y)))
		{
			posSoldier.y -= SOLDIER_SPEED;
			sprite->changeAnimation(STAND_DOWN);
		}
	}
}

void Soldier::move() {
	changeDirectionTimer = (changeDirectionTimer + 1) % SOLDIER_CHANGE_DIRECTION_DELAY;
	if(changeDirectionTimer==0)
	{
		lastDirection = currentDirection;
	}
	move(lastDirection);
}


void Soldier::update(int deltaTime)
{
	sprite->update(deltaTime);
	glm::ivec2 playerPos = player->GetPosition();
	int diffX = playerPos.x - posSoldier.x;
	int diffY = playerPos.y - posSoldier.y;
	std::cout <<"" << std::endl;
	std::cout << "Player pos: (" << playerPos.x << ", " << playerPos.y << ")" << std::endl;
	std::cout << "Soldier pos: (" << posSoldier.x << ", " << posSoldier.y << ")" << std::endl;
	std::cout << "DiffX: " << diffX << ", DiffY: " << diffY << std::endl;
	std::cout <<"" << std::endl;
	if (abs(diffX) > abs(diffY)) {
		if (diffX < 0) currentDirection = LEFT;
		else currentDirection = RIGHT;
	}
	else {
		if (diffY < 0) currentDirection = UP;
		else currentDirection = DOWN;
	}

	move();
	if(false)
	{
		if ((sprite->animation() == MOVE_LEFT) || (sprite->animation() == PUNCH_LEFT))
			sprite->changeAnimation(STAND_LEFT);
		else if ((sprite->animation() == MOVE_RIGHT) || (sprite->animation() == PUNCH_RIGHT))
			sprite->changeAnimation(STAND_RIGHT);
		else if ((sprite->animation() == MOVE_UP) || (sprite->animation() == PUNCH_UP))
			sprite->changeAnimation(STAND_UP);
		else if ((sprite->animation() == MOVE_DOWN) || (sprite->animation() == PUNCH_DOWN))
			sprite->changeAnimation(STAND_DOWN);
	}

	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posSoldier.x), float(tileMapDispl.y + posSoldier.y)));
}

void Soldier::render(glm::mat4 modelview)
{
	sprite->render(modelview);
}

void Soldier::setTileMap(TileMap* tileMap)
{
	map = tileMap;
}

void Soldier::setPosition(const glm::vec2& pos)
{
	posSoldier = pos;
	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posSoldier.x), float(tileMapDispl.y + posSoldier.y)));
}




