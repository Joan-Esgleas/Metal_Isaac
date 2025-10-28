#include "Fist.h"

enum PlayerAnims
{
	STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN,
	MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
	PUNCH_LEFT, PUNCH_RIGHT, PUNCH_UP, PUNCH_DOWN
};

void Fist::init(ShaderProgram& shaderProgram) {
	sprite_size.x = 32;
	sprite_size.y = 32;

	color = glm::fvec4(1.0f, 1.0f, 1.0f, 1.0f);

	attackAnimDuration = 100;
	attackCooldown = attackAnimDuration * 3;
	damage = 10;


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
	sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f, 0.25f));
	sprite->addKeyframe(MOVE_LEFT, glm::vec2(0.f, 0.5f));

	sprite->setAnimationSpeed(MOVE_RIGHT, 8);
	sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25, 0.25f));
	sprite->addKeyframe(MOVE_RIGHT, glm::vec2(0.25, 0.5f));

	sprite->setAnimationSpeed(MOVE_UP, 8);
	sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f, 0.25f));
	sprite->addKeyframe(MOVE_UP, glm::vec2(0.75f, 0.5f));

	sprite->setAnimationSpeed(MOVE_DOWN, 8);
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
	this->sprite = sprite;
}

void Fist::attack() {
	attackCooldownTimer = attackCooldown;
	attackAnimTimer = attackAnimDuration;
	if (sprite->animation() == STAND_LEFT)
		sprite->changeAnimation(PUNCH_LEFT);
	if (sprite->animation() == STAND_RIGHT)
		sprite->changeAnimation(PUNCH_RIGHT);
	if (sprite->animation() == STAND_UP)
		sprite->changeAnimation(PUNCH_UP);
	if (sprite->animation() == STAND_DOWN)
		sprite->changeAnimation(PUNCH_DOWN);
}

bool Fist::can_attack() {
	return attackCooldownTimer <= 0;
}

void Fist::changeAnimation(int animationID) {
	if (sprite->animation() != animationID)
		sprite->changeAnimation(animationID);
}

void Fist::hit(Character& enemy) {
	bool r = check_colision_target_left(enemy);
	r = r || check_colision_target_right(enemy);
	r = r || check_colision_target_up(enemy);
	r = r || check_colision_target_down(enemy);

	if(r)
		enemy.takeDamage(damage);
}

void Fist::ildeAnimation() {
	if ((sprite->animation() == MOVE_LEFT) || (sprite->animation() == PUNCH_LEFT))
		sprite->changeAnimation(STAND_LEFT);
	else if ((sprite->animation() == MOVE_RIGHT) || (sprite->animation() == PUNCH_RIGHT))
		sprite->changeAnimation(STAND_RIGHT);
	else if ((sprite->animation() == MOVE_UP) || (sprite->animation() == PUNCH_UP))
		sprite->changeAnimation(STAND_UP);
	else if ((sprite->animation() == MOVE_DOWN) || (sprite->animation() == PUNCH_DOWN))
		sprite->changeAnimation(STAND_DOWN);
}

void Fist::update(int deltaTime) {
	attackCooldownTimer -= deltaTime;
	if (attackCooldownTimer <= 0) {
		attackCooldownTimer = 0;
	}
	attackAnimTimer -= deltaTime;
	if (attackAnimTimer <= 0) {
		if (sprite->animation() == PUNCH_LEFT)
			sprite->changeAnimation(STAND_LEFT);
		if (sprite->animation() == PUNCH_RIGHT)
			sprite->changeAnimation(STAND_RIGHT);
		if (sprite->animation() == PUNCH_UP)
			sprite->changeAnimation(STAND_UP);
		if (sprite->animation() == PUNCH_DOWN)
			sprite->changeAnimation(STAND_DOWN);
		attackAnimTimer = 0;
	}
}

bool Fist::check_colision_target_left(Character& target) {
	glm::vec2 targetPos = target.getPosition();
	glm::vec2 targetCol = target.getColisionSize();

	if (sprite->getPosition().x <= targetPos.x + targetCol.x &&
		sprite->getPosition().x + collision_size.x >= targetPos.x &&
		sprite->getPosition().y <= targetPos.y + targetCol.x &&
		sprite->getPosition().y + collision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Fist::check_colision_target_right(Character& target) {
	glm::vec2 targetPos = target.getPosition();
	glm::vec2 targetCol = target.getColisionSize();

	if (sprite->getPosition().x <= targetPos.x + targetCol.x &&
		sprite->getPosition().x + collision_size.x >= targetPos.x &&
		sprite->getPosition().y <= targetPos.y + targetCol.x &&
		sprite->getPosition().y + collision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Fist::check_colision_target_up(Character& target) {
	glm::vec2 targetPos = target.getPosition();
	glm::vec2 targetCol = target.getColisionSize();

	if (sprite->getPosition().x <= targetPos.x + targetCol.x &&
		sprite->getPosition().x + collision_size.x >= targetPos.x &&
		sprite->getPosition().y <= targetPos.y + targetCol.y &&
		sprite->getPosition().y + collision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}
bool Fist::check_colision_target_down(Character& target) {
	glm::vec2 targetPos = target.getPosition();
	glm::vec2 targetCol = target.getColisionSize();

	if (sprite->getPosition().x <= targetPos.x + targetCol.x &&
		sprite->getPosition().x + collision_size.x >= targetPos.x &&
		sprite->getPosition().y <= targetPos.y + targetCol.y &&
		sprite->getPosition().y + collision_size.y >= targetPos.y)
	{
		return true;
	}

	return false;
}