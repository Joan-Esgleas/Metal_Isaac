#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Player.h"
#include "Game.h"


#define JUMP_ANGLE_STEP 4
#define JUMP_HEIGHT 96
#define FALL_STEP 4


enum PlayerAnims
{
	STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN, 
	MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
	PUNCH_LEFT, PUNCH_RIGHT, PUNCH_UP, PUNCH_DOWN
};


void Player::init(const glm::ivec2 &tileMapPos, ShaderProgram &shaderProgram)
{
	bJumping = false;
	spritesheet.loadFromFile("images/mySolidSnake2.png", TEXTURE_PIXEL_FORMAT_RGBA);
	sprite = Sprite::createSprite(glm::ivec2(PLAYER_SPRITE_SIZE_X, PLAYER_SPRITE_SIZE_Y), glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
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
	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posPlayer.x), float(tileMapDispl.y + posPlayer.y)));
	
}

void Player::update(int deltaTime)
{
	sprite->update(deltaTime);
	if(Game::instance().getKey(GLFW_KEY_LEFT) || Game::instance().getKey(GLFW_KEY_A))
	{
		if(sprite->animation() != MOVE_LEFT)
			sprite->changeAnimation(MOVE_LEFT);
		posPlayer.x -= PLAYER_SPEED;
		if(map->collisionMoveLeft(posPlayer, glm::ivec2(PLAYER_COLISION_SIZE_X, PLAYER_COLISION_SIZE_Y)))
		{
			posPlayer.x += PLAYER_SPEED;
			sprite->changeAnimation(STAND_LEFT);
		}
	}
	else if(Game::instance().getKey(GLFW_KEY_RIGHT) || Game::instance().getKey(GLFW_KEY_D))
	{
		if(sprite->animation() != MOVE_RIGHT)
			sprite->changeAnimation(MOVE_RIGHT);
		posPlayer.x += PLAYER_SPEED;
		if(map->collisionMoveRight(posPlayer, glm::ivec2(PLAYER_COLISION_SIZE_X, PLAYER_COLISION_SIZE_Y)))
		{
			posPlayer.x -= PLAYER_SPEED;
			sprite->changeAnimation(STAND_RIGHT);
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_UP) || Game::instance().getKey(GLFW_KEY_W))
	{
		if (sprite->animation() != MOVE_UP)
			sprite->changeAnimation(MOVE_UP);
		posPlayer.y -= PLAYER_SPEED;
		if (map->collisionMoveUp(posPlayer, glm::ivec2(PLAYER_COLISION_SIZE_X, PLAYER_COLISION_SIZE_Y)))
		{
			posPlayer.y += PLAYER_SPEED;
			sprite->changeAnimation(STAND_UP);
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_DOWN) || Game::instance().getKey(GLFW_KEY_S))
	{
		if (sprite->animation() != MOVE_DOWN)
			sprite->changeAnimation(MOVE_DOWN);
		posPlayer.y += PLAYER_SPEED;
		if (map->collisionMoveDown(posPlayer, glm::ivec2(PLAYER_COLISION_SIZE_X, PLAYER_COLISION_SIZE_Y)))
		{
			posPlayer.y -= PLAYER_SPEED;
			sprite->changeAnimation(STAND_DOWN);
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_Z))
	{
		if (sprite->animation() == STAND_LEFT)
			sprite->changeAnimation(PUNCH_LEFT);
		if (sprite->animation() == STAND_RIGHT)
			sprite->changeAnimation(PUNCH_RIGHT);
		if (sprite->animation() == STAND_UP)
			sprite->changeAnimation(PUNCH_UP);
		if (sprite->animation() == STAND_DOWN)
			sprite->changeAnimation(PUNCH_DOWN);
	}
	else
	{
		if((sprite->animation() == MOVE_LEFT) || (sprite->animation() == PUNCH_LEFT))
			sprite->changeAnimation(STAND_LEFT);
		else if((sprite->animation() == MOVE_RIGHT) || (sprite->animation() == PUNCH_RIGHT))
			sprite->changeAnimation(STAND_RIGHT);
		else if ((sprite->animation() == MOVE_UP) || (sprite->animation() == PUNCH_UP))
			sprite->changeAnimation(STAND_UP);
		else if ((sprite->animation() == MOVE_DOWN) || (sprite->animation() == PUNCH_DOWN))
			sprite->changeAnimation(STAND_DOWN);
	}
	/**
	if(bJumping)
	{
		jumpAngle += JUMP_ANGLE_STEP;
		if(jumpAngle == 180)
		{
			bJumping = false;
			posPlayer.y = startY;
		}
		else
		{
			posPlayer.y = int(startY - 96 * sin(3.14159f * jumpAngle / 180.f));
			if(jumpAngle > 90)
				bJumping = !map->collisionMoveDown(posPlayer, glm::ivec2(32, 32), &posPlayer.y);
		}
	}
	else
	{
		posPlayer.y += FALL_STEP;
		if(map->collisionMoveDown(posPlayer, glm::ivec2(32, 32), &posPlayer.y))
		{
			if(Game::instance().getKey(GLFW_KEY_UP))
			{
				bJumping = true;
				jumpAngle = 0;
				startY = posPlayer.y;
			}
		}
	}
	**/
	
	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posPlayer.x), float(tileMapDispl.y + posPlayer.y)));
}

void Player::render(glm::mat4 modelview)
{
	sprite->render(modelview);
}

void Player::setTileMap(TileMap *tileMap)
{
	map = tileMap;
}

void Player::setPosition(const glm::vec2 &pos)
{
	posPlayer = pos;
	sprite->setPosition(glm::vec2(float(tileMapDispl.x + posPlayer.x), float(tileMapDispl.y + posPlayer.y)));
}




