#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Soldier.h"
#include "Game.h"
#include "Audio.h"

enum SoldierAnims
{
	STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN,
	MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
	PUNCH_LEFT, PUNCH_RIGHT, PUNCH_UP, PUNCH_DOWN
};



Soldier::~Soldier()
{
	player = NULL;
	Character::~Character();
}

void Soldier::init(ShaderProgram& shaderProgram)
{

	sprite_size.x = 32;
	sprite_size.y = 32;

	colision_size.x = 32;
	colision_size.y = 32;

	movement_speed = 1.5;

	color = glm::fvec4(1.0f, 1.0f, 1.0f, 1.0f);

	health = 100;

	bullet.init(shaderProgram);
	hurtDuration =600;
	hurtTimer =0;

	changeState(PATROL);

	spritesheet.loadFromFile("images/mySolidSnake2.png", TEXTURE_PIXEL_FORMAT_RGBA);
	sprite = Sprite::createSprite(glm::ivec2(sprite_size.x, sprite_size.y), glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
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
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));

	lastDirection = NONE;
	changeDirectionTimer = 0;
	changeIldeDirectionTimer = 0;
}

void Soldier::setObjective(Character& objective) {
	player = &objective;
	bullet.setInactive();
	bullet.setTarget(*player);
}

bool Soldier::check_colision_player_left() {
	glm::ivec2 playerPos = player->getPosition();
	glm::ivec2 player_colision = player->getColisionSize();

	if (position.x <= playerPos.x + player_colision.x &&
		position.x + colision_size.x >= playerPos.x &&
		position.y <= playerPos.y + player_colision.x &&
		position.y + colision_size.y >= playerPos.y)
	{
		return true;
	}

	return false;
}

bool Soldier::check_colision_player_right() {
	glm::ivec2 playerPos = player->getPosition();
	glm::ivec2 player_colision = player->getColisionSize();


	if (position.x <= playerPos.x + player_colision.x &&
		position.x + colision_size.x >= playerPos.x &&
		position.y <= playerPos.y + player_colision.x &&
		position.y + colision_size.y >= playerPos.y)
	{
		return true;
	}

	return false;
}

bool Soldier::check_colision_player_up() {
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

bool Soldier::check_colision_player_down() {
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

void Soldier::move() {
	if (changeDirectionTimer <= 0)
	{
		lastDirection = currentDirection;
	}
	if (lastDirection == LEFT)
	{
		if (sprite->animation() != MOVE_LEFT)
			sprite->changeAnimation(MOVE_LEFT);
		position.x -= movement_speed;
		if (map->collisionMoveLeft(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x += movement_speed;
			sprite->changeAnimation(STAND_LEFT);
		}
	}
	else if (lastDirection == RIGHT)
	{
		if (sprite->animation() != MOVE_RIGHT)
			sprite->changeAnimation(MOVE_RIGHT);
		position.x += movement_speed;
		if (map->collisionMoveRight(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x -= movement_speed;
			sprite->changeAnimation(STAND_RIGHT);
		}
	}
	else if (lastDirection == UP)
	{
		if (sprite->animation() != MOVE_UP)
			sprite->changeAnimation(MOVE_UP);
		position.y -= movement_speed;
		if (map->collisionMoveUp(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y += movement_speed;
			sprite->changeAnimation(STAND_UP);
		}
	}
	else if (lastDirection == DOWN)
	{
		if (sprite->animation() != MOVE_DOWN)
			sprite->changeAnimation(MOVE_DOWN);
		position.y += movement_speed;
		if (map->collisionMoveDown(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y -= movement_speed;
			sprite->changeAnimation(STAND_DOWN);
		}
	}
}

void Soldier::updateTimers(int delta_time) {
	if (hurtTimer > 0) {
		hurtTimer -= delta_time;
		if (hurtTimer < 0) hurtTimer = 0;
	}

	if (changeDirectionTimer >0)
		changeDirectionTimer -= delta_time;
	else
		changeDirectionTimer = SOLDIER_CHANGE_DIRECTION_DELAY;

	if (changeIldeDirectionTimer > 0)
		changeIldeDirectionTimer -= delta_time;
	else
		changeIldeDirectionTimer = SOLDIER_IDLE_TIME_DELAY;
}

bool Soldier::check_colision_player() {
	bool r = check_colision_player_left();
	r = r || check_colision_player_right();
	r = r || check_colision_player_up();
	r = r || check_colision_player_down();
	return r;
}

void Soldier::moveTowardsPlayer() {
	glm::ivec2 playerPos = player->getPosition();
	glm::ivec2 posSoldier = this->getPosition();
	int diffX = playerPos.x - posSoldier.x;
	int diffY = playerPos.y - posSoldier.y;
	if (abs(diffX) > abs(diffY)) {
		if (diffX < 0) currentDirection = LEFT;
		else currentDirection = RIGHT;
	}
	else {
		if (diffY < 0) currentDirection = UP;
		else currentDirection = DOWN;
	}

	glm::vec2 futurePos = position;
	futurePos.x += (currentDirection == LEFT) ? -movement_speed : (currentDirection == RIGHT) ? movement_speed : 0;
	futurePos.y += (currentDirection == UP) ? -movement_speed : (currentDirection == DOWN) ? movement_speed : 0;
	if (map->collisionMoveLeft(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if(rand() % 2)
			currentDirection = rand() % 2 == 0 ? UP : DOWN;
		else
			currentDirection = RIGHT;
	}
	else if (map->collisionMoveRight(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? UP : DOWN;
		else
			currentDirection = LEFT;
	}
	else if (map->collisionMoveUp(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? LEFT : RIGHT;
		else
			currentDirection = DOWN;
	}
	else if (map->collisionMoveDown(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? LEFT : RIGHT;
		else
			currentDirection = UP;
	}
}

void Soldier::attackPlayer(int deltaTime) {
	if (!bullet.isActive()) {
		bullet.setTileMap(map);
		bullet.setPosition(position);
		glm::vec2 diff = player->getPosition() - position;
		if (diff == glm::vec2(0.0f))
			diff = glm::vec2(1.0f, 0.0f);
		bullet.setDirection(glm::normalize(diff));
		bullet.setActive();
	}
	moveTowardsPlayer();
	move();
}

void Soldier::patrol(int deltaTime) {
	glm::vec2 futurePos = position;
	futurePos.x += (currentDirection == LEFT) ? -movement_speed : (currentDirection == RIGHT) ? movement_speed : 0;
	futurePos.y += (currentDirection == UP) ? -movement_speed : (currentDirection == DOWN) ? movement_speed : 0;
	if (map->collisionMoveLeft(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? UP : DOWN;
		else
			currentDirection = RIGHT;
	}
	else if (map->collisionMoveRight(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? UP : DOWN;
		else
			currentDirection = LEFT;
	}
	else if (map->collisionMoveUp(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? LEFT : RIGHT;
		else
			currentDirection = DOWN;
	}
	else if (map->collisionMoveDown(futurePos, glm::ivec2(colision_size.x, colision_size.y))) {
		if (rand() % 2)
			currentDirection = rand() % 2 == 0 ? LEFT : RIGHT;
		else
			currentDirection = UP;
	}
	move();
	if (playerInFieldOfview())
		changeState(ATTACK);

}

void Soldier::idle(int deltaTime) {
	if (rand() % 2)
		currentDirection = rand() % 2 == 0 ? UP : DOWN;
	else
		currentDirection = rand() % 2 == 0 ? LEFT : RIGHT;

	if (changeIldeDirectionTimer <= 0)
	{
		lastDirection = currentDirection;
	}
	if (lastDirection == LEFT)
	{
		sprite->changeAnimation(STAND_LEFT);
	}
	else if (lastDirection == RIGHT)
	{
		sprite->changeAnimation(STAND_RIGHT);
	}
	else if (lastDirection == UP)
	{
		sprite->changeAnimation(STAND_UP);
	}
	else if (lastDirection == DOWN)
	{
		sprite->changeAnimation(STAND_DOWN);
	}
	if (playerInFieldOfview())
		changeState(ATTACK);
}

void Soldier::update(int deltaTime)
{
	// Do nothing if dead (prevents interactions and updates)
	if (GetHealth() <=0) return;

	sprite->update(deltaTime);
	bullet.update(deltaTime);
	updateTimers(deltaTime);

	color = (hurtTimer >0) ? glm::fvec4(1.0f,0.0f,0.0f,1.0f) : glm::fvec4(1.0f,1.0f,1.0f,1.0f);

	switch (currentState) {
		case ILDE:
			idle(deltaTime);
			break;
		case PATROL:
			patrol(deltaTime);
			break;
		case ATTACK:
			attackPlayer(deltaTime);
			break;
		default:
			idle(deltaTime);
			break;
	}

	check_colision_player();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Soldier::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
	if (GetHealth() <=0) return; // do not render when dead

	shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
	sprite->render(modelview);
	if (bullet.isActive()) 
		bullet.render(modelview, shaderProgram);
}

bool Soldier::playerInFieldOfview() {

	glm::vec2 diff = position - player->getPosition();
	double alfa = 90.0f;
	if (diff.y != 0.0) {
		alfa = glm::atan(diff.x / diff.y);
		alfa = glm::degrees(alfa);
	}
	double maxang = 10.0f;
	glm::vec2 inc = glm::normalize(diff);
	glm::vec2 p = position;

	switch(lastDirection){
	case UP:
		if (diff.y >= 0 and abs(alfa) <= maxang) {
			while (p.y >= player->getPosition().y) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case DOWN:
		if (diff.y < 0 and abs(alfa) <= maxang) {
			while (p.y <= player->getPosition().y) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case LEFT:
		if (diff.x >= 0 and (alfa >= 90 - maxang / 2 or alfa <= -90 + maxang / 2)) {
			while (p.x >= player->getPosition().x) {
				if (mapCollider(p, colision_size))
					return false;
				p -= inc;
			}
			return true;
		}
		break;
	case RIGHT:
		if (diff.x < 0 and (alfa >= 90 - maxang / 2 or alfa <= -90 + maxang / 2)) {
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

void Soldier::takeDamage(int damage) {
	if (GetHealth() <=0) return;

	Character::takeDamage(damage);
	hurtTimer = hurtDuration;
	Audio::PlayOneShot("audio/monster_yell.wav",0.1f);
}