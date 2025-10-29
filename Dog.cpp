#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Dog.h"
#include "Game.h"
#include "Audio.h"


 enum DogAnims
 {
 STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN,
 MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
 ATTACK_LEFT, ATTACK_RIGHT, ATTACK_UP, ATTACK_DOWN
 };


Dog::~Dog()
{
 player = NULL;
 Character::~Character();
}

void Dog::init(ShaderProgram& shaderProgram)
{
 sprite_size = glm::ivec2(32,32);
 colision_size = glm::ivec2(28,28);

 movement_speed =1.7f;
 color = glm::fvec4(1.0f);

 health =60;

 hurtDuration =600;
 hurtTimer =0;
 changeDirectionTimer =0;
 changeIdleDirectionTimer =0;
 currentState = State::IDLE;
 lastDirection = Direction::NONE;
 currentDirection = Direction::NONE;

 spritesheet.loadFromFile("images/myDog.png", TEXTURE_PIXEL_FORMAT_RGBA);
 sprite = Sprite::createSprite(glm::ivec2(sprite_size.x, sprite_size.y), glm::vec2(0.25f,0.25f), &spritesheet, &shaderProgram);
 sprite->setNumberAnimations(12);

 sprite->setAnimationSpeed(STAND_LEFT,8);
 sprite->addKeyframe(STAND_LEFT, glm::vec2(0.f,0.f));

 sprite->setAnimationSpeed(STAND_RIGHT,8);
 sprite->addKeyframe(STAND_RIGHT, glm::vec2(0.25f,0.f));

 sprite->setAnimationSpeed(STAND_UP,8);
 sprite->addKeyframe(STAND_UP, glm::vec2(0.75f,0.f));

 sprite->setAnimationSpeed(STAND_DOWN,8);
 sprite->addKeyframe(STAND_DOWN, glm::vec2(0.5f,0.f));

 sprite->setAnimationSpeed(MOVE_LEFT,10);
 sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f,0.25f));
 sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f,0.5f));

 sprite->setAnimationSpeed(MOVE_RIGHT,10);
 sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25f,0.25f));
 sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25f,0.5f));

 sprite->setAnimationSpeed(MOVE_UP,10);
 sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f,0.25f));
 sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f,0.5f));

 sprite->setAnimationSpeed(MOVE_DOWN,10);
 sprite->addKeyframe(MOVE_DOWN, glm::vec2(0.5f,0.25f));
 sprite->addKeyframe(MOVE_DOWN, glm::vec2(0.5f,0.5f));

 sprite->setAnimationSpeed(ATTACK_LEFT,12);
 sprite->addKeyframe(ATTACK_LEFT, glm::vec2(0.f,0.75f));

 sprite->setAnimationSpeed(ATTACK_RIGHT,12);
 sprite->addKeyframe(ATTACK_RIGHT, glm::vec2(0.25f,0.75f));

 sprite->setAnimationSpeed(ATTACK_UP,12);
 sprite->addKeyframe(ATTACK_UP, glm::vec2(0.75f,0.75f));

 sprite->setAnimationSpeed(ATTACK_DOWN,12);
 sprite->addKeyframe(ATTACK_DOWN, glm::vec2(0.5f,0.75f));

 sprite->changeAnimation(0);
 sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Dog::setObjective(Character& objective) {
 player = &objective;
}

bool Dog::checkCollisionWithPlayer() {
 if (!player) return false;
 glm::ivec2 playerPos = player->getPosition();
 glm::ivec2 player_colision = player->getColisionSize();

 if (position.x <= playerPos.x + player_colision.x &&
 position.x + colision_size.x >= playerPos.x &&
 position.y <= playerPos.y + player_colision.y &&
 position.y + colision_size.y >= playerPos.y)
 {
 return true;
 }
 return false;
}

void Dog::move() {
 if (changeDirectionTimer <=0) {
 lastDirection = currentDirection;
 }
 switch (lastDirection) {
 case Direction::LEFT:
 if (sprite->animation() != MOVE_LEFT) sprite->changeAnimation(MOVE_LEFT);
 position.x -= movement_speed;
 if (map->collisionMoveLeft(position, colision_size)) { position.x += movement_speed; sprite->changeAnimation(STAND_LEFT); }
 break;
 case Direction::RIGHT:
 if (sprite->animation() != MOVE_RIGHT) sprite->changeAnimation(MOVE_RIGHT);
 position.x += movement_speed;
 if (map->collisionMoveRight(position, colision_size)) { position.x -= movement_speed; sprite->changeAnimation(STAND_RIGHT); }
 break;
 case Direction::UP:
 if (sprite->animation() != MOVE_UP) sprite->changeAnimation(MOVE_UP);
 position.y -= movement_speed;
 if (map->collisionMoveUp(position, colision_size)) { position.y += movement_speed; sprite->changeAnimation(STAND_UP); }
 break;
 case Direction::DOWN:
 if (sprite->animation() != MOVE_DOWN) sprite->changeAnimation(MOVE_DOWN);
 position.y += movement_speed;
 if (map->collisionMoveDown(position, colision_size)) { position.y -= movement_speed; sprite->changeAnimation(STAND_DOWN); }
 break;
 default:
 break;
 }
}

void Dog::updateTimers(int delta_time) {
 if (hurtTimer >0) { hurtTimer -= delta_time; if (hurtTimer <0) hurtTimer =0; }
 if (changeDirectionTimer >0) changeDirectionTimer -= delta_time; else changeDirectionTimer =250;
 if (changeIdleDirectionTimer >0) changeIdleDirectionTimer -= delta_time; else changeIdleDirectionTimer =1500;
}

void Dog::moveTowardsPlayer() {
	glm::ivec2 playerPos = player->getPosition();
	glm::ivec2 posSoldier = this->getPosition();
	int diffX = playerPos.x - posSoldier.x;
	int diffY = playerPos.y - posSoldier.y;
	if (abs(diffX) > abs(diffY)) {
		if (diffX <0) currentDirection = Direction::LEFT;
		else currentDirection = Direction::RIGHT;
	}
	else {
		if (diffY <0) currentDirection = Direction::UP;
		else currentDirection = Direction::DOWN;
	}

	glm::vec2 futurePos = position;
	futurePos.x += (currentDirection == Direction::LEFT) ? -movement_speed : (currentDirection == Direction::RIGHT) ? movement_speed :0;
	futurePos.y += (currentDirection == Direction::UP) ? -movement_speed : (currentDirection == Direction::DOWN) ? movement_speed :0;
	if (map->collisionMoveLeft(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::UP : Direction::DOWN;
		else
			currentDirection = Direction::RIGHT;
	}
	else if (map->collisionMoveRight(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::UP : Direction::DOWN;
		else
			currentDirection = Direction::LEFT;
	}
	else if (map->collisionMoveUp(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::LEFT : Direction::RIGHT;
		else
			currentDirection = Direction::DOWN;
	}
	else if (map->collisionMoveDown(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::LEFT : Direction::RIGHT;
		else
			currentDirection = Direction::UP;
	}
}

bool Dog::playerInFieldOfview() {

	glm::vec2 diff = position - player->getPosition();
	double alfa =90.0f;
	if (diff.y !=0.0) {
		alfa = glm::atan(diff.x / diff.y);
		alfa = glm::degrees(alfa);
	}
	double maxang =10.0f;
	glm::vec2 inc = glm::normalize(diff);
	glm::vec2 p = position;

	switch (lastDirection) {
	case Direction::UP:
		if (diff.y >=0 and abs(alfa) <= maxang) {
			while (p.y >= player->getPosition().y) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case Direction::DOWN:
		if (diff.y <0 and abs(alfa) <= maxang) {
			while (p.y <= player->getPosition().y) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case Direction::LEFT:
		if (diff.x >=0 and (alfa >=90 - maxang /2 or alfa <= -90 + maxang /2)) {
			while (p.x >= player->getPosition().x) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case Direction::RIGHT:
		if (diff.x <0 and (alfa >=90 - maxang /2 or alfa <= -90 + maxang /2)) {
			while (p.x <= player->getPosition().x) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	default:
		break;
	}
	return false;
}

void Dog::attackPlayer(int deltaTime) {
	moveTowardsPlayer();
	move();
	if (checkCollisionWithPlayer()) player->takeDamage(10);
 }

void Dog::patrol(int deltaTime) {
	glm::vec2 futurePos = position;
	futurePos.x += (currentDirection == Direction::LEFT) ? -movement_speed : (currentDirection == Direction::RIGHT) ? movement_speed :0;
	futurePos.y += (currentDirection == Direction::UP) ? -movement_speed : (currentDirection == Direction::DOWN) ? movement_speed :0;
	if (map->collisionMoveLeft(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::UP : Direction::DOWN;
		else
			currentDirection = Direction::RIGHT;
	}
	else if (map->collisionMoveRight(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::UP : Direction::DOWN;
		else
			currentDirection = Direction::LEFT;
	}
	else if (map->collisionMoveUp(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::LEFT : Direction::RIGHT;
		else
			currentDirection = Direction::DOWN;
	}
	else if (map->collisionMoveDown(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() %2)
			currentDirection = rand() %2 ==0 ? Direction::LEFT : Direction::RIGHT;
		else
			currentDirection = Direction::UP;
	}
	move();
	if (playerInFieldOfview())
		changeState(State::ATTACK);
}

void Dog::idle(int deltaTime) {
 if (rand() %2) currentDirection = (rand() %2 ==0) ? Direction::UP : Direction::DOWN; else currentDirection = (rand() %2 ==0) ? Direction::LEFT : Direction::RIGHT;
 if (changeIdleDirectionTimer <=0) lastDirection = currentDirection;
 switch (lastDirection) {
 case Direction::LEFT: sprite->changeAnimation(STAND_LEFT); break;
 case Direction::RIGHT: sprite->changeAnimation(STAND_RIGHT); break;
 case Direction::UP: sprite->changeAnimation(STAND_UP); break;
 case Direction::DOWN: sprite->changeAnimation(STAND_DOWN); break;
 default: break;
 }
 if (playerInFieldOfview()) currentState = State::ATTACK;
}

void Dog::update(int deltaTime)
{
 if (GetHealth() <=0) return;
 sprite->update(deltaTime);
 updateTimers(deltaTime);
 color = (hurtTimer >0) ? glm::fvec4(1.0f,0.0f,0.0f,1.0f) : glm::fvec4(1.0f);
 switch (currentState) {
 case State::IDLE: idle(deltaTime); break;
 case State::PATROL: patrol(deltaTime); break;
 case State::ATTACK: attackPlayer(deltaTime); break;
 }
 checkCollisionWithPlayer();
 sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Dog::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
 if (GetHealth() <=0) return;
 shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
 sprite->render(modelview);
}

void Dog::takeDamage(int damage) {
 if (GetHealth() <=0) return;
 Character::takeDamage(damage);
 hurtTimer = hurtDuration;
 Audio::PlayOneShot("audio/monster_yell.wav",0.1f);
}
