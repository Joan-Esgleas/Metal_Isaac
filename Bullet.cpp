#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Bullet.h"
#include "Game.h"

void Bullet::init(ShaderProgram& shaderProgram)
{
	speed = 3.f;
	damage = 10;

	sprite_size.x = 32;
	sprite_size.y = 32;

	colision_size.x = 6;
	colision_size.y = 6;

	color = glm::fvec4(1.0f, 1.0f, 1.0f, 1.0f);

	targets = std::vector<Character*>(0);

	active = false;

	spritesheet.loadFromFile("images/bullet.png", TEXTURE_PIXEL_FORMAT_RGBA);
	sprite = Sprite::createSprite(glm::ivec2(sprite_size.x, sprite_size.y), glm::vec2(1.0f/9.0f, 0.25), &spritesheet, &shaderProgram);
	sprite->setNumberAnimations(1);
	sprite->addKeyframe(0, glm::vec2(float((2 % 8) * 0.25), float((2 / 4) * 0.25)));
	sprite->changeAnimation(0);
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Bullet::update(int deltaTime)
{
	if (!active) return;
	position += direction * speed;
	if (map->collisionMoveUp(position, colision_size)
		|| map->collisionMoveDown(position, colision_size)
		|| map->collisionMoveLeft(position, colision_size)
		|| map->collisionMoveRight(position, colision_size)) {
		active = false;
		return;
	}

	for (auto t : targets) {
		if (t->GetHealth() > 0 and check_colision_target(*t)) {
			t->takeDamage(damage);
			active = false;
		}
	}
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}


void Bullet::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
	if (!active) return;
	shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
	sprite->render(modelview);
}

void Bullet::setTileMap(TileMap* tileMap)
{
	map = tileMap;
}

void Bullet::setTarget(Character& target) {
	targets.push_back(&target);
}

bool Bullet::check_colision_target_left(Character& target) {
	glm::ivec2 targetPos = target.getPosition();
	glm::ivec2 targetCol = target.getColisionSize();

	if (position.x <= targetPos.x + targetCol.x &&
		position.x + colision_size.x >= targetPos.x &&
		position.y <= targetPos.y + targetCol.x &&
		position.y + colision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Bullet::check_colision_target_right(Character& target) {
	glm::ivec2 targetPos = target.getPosition();
	glm::ivec2 targetCol = target.getColisionSize();


	if (position.x <= targetPos.x + targetCol.x &&
		position.x + colision_size.x >= targetPos.x &&
		position.y <= targetPos.y + targetCol.x &&
		position.y + colision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Bullet::check_colision_target_up(Character& target) {
	glm::ivec2 targetPos = target.getPosition();
	glm::ivec2 targetCol = target.getColisionSize();


	if (position.x <= targetPos.x + targetCol.x &&
		position.x + colision_size.x >= targetPos.x &&
		position.y <= targetPos.y + targetCol.y &&
		position.y + colision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Bullet::check_colision_target_down(Character& target) {
	glm::ivec2 targetPos = target.getPosition();
	glm::ivec2 targetCol = target.getColisionSize();


	if (position.x <= targetPos.x + targetCol.x &&
		position.x + colision_size.x >= targetPos.x &&
		position.y <= targetPos.y + targetCol.y &&
		position.y + colision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Bullet::check_colision_target(Character& target) {
	bool r = check_colision_target_left(target);
	r = r || check_colision_target_right(target);
	r = r || check_colision_target_up(target);
	r = r || check_colision_target_down(target);

	return r;
}