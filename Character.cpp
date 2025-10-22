#include "Character.h"

Character::~Character() {
	sprite = NULL;
	map = NULL;
}

void Character::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{

	shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
	sprite->render(modelview);
}

void Character::setTileMap(TileMap* tileMap)
{
	map = tileMap;
}

void Character::setPosition(const glm::vec2& pos)
{
	position = pos;
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Character::takeDamage(int damage) {
	health -= damage;
	color = glm::fvec4(1.0f, 0.0f, 0.0f, 1.0f);
}

bool Character::mapCollider(glm::vec2 pos, glm::vec2 size) {
	return map->collisionMoveLeft(pos, size) || map->collisionMoveRight(pos, size)
		|| map->collisionMoveDown(pos, size) || map->collisionMoveUp(pos, size);
}