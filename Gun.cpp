#include "Gun.h"

enum PlayerAnims
{
	STAND_LEFT, STAND_RIGHT, STAND_UP, STAND_DOWN,
	MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN,
	PUNCH_LEFT, PUNCH_RIGHT, PUNCH_UP, PUNCH_DOWN
};

void Gun::init(ShaderProgram& shaderProgram) {
	sprite_size.x = 32;
	sprite_size.y = 32;

	color = glm::fvec4(1.0f, 1.0f, 1.0f, 1.0f);

	attackAnimDuration = 100;
	attackCooldown = attackAnimDuration * 3;
	damage = 10;

	int max_num_bullets = 8;
	bullets = vector<Bullet*>(max_num_bullets);

	for (int i = 0; i < max_num_bullets; ++i) {
		bullets[i] = new Bullet();
		bullets[i]->init(shaderProgram);
		bullets[i]->setInactive();
	}

	spritesheet.loadFromFile("images/mySolidSnake2Gun.png", TEXTURE_PIXEL_FORMAT_RGBA);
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

void Gun::attack() {
	attackCooldownTimer = attackCooldown;
	attackAnimTimer = attackAnimDuration;
	int id_bullet;
	for (id_bullet = 0; id_bullet < (int)bullets.size(); ++id_bullet) {
		if (!bullets[id_bullet]->isActive())
			break;
		if (id_bullet == bullets.size() - 1 and
			bullets[id_bullet]->isActive()) return;
	}
	bullets[id_bullet]->setTileMap(map);
	bullets[id_bullet]->setPosition(sprite->getPosition());
	bullets[id_bullet]->setDirection(glm::vec2(-1.0, 0.0));
	if (sprite->animation() == STAND_LEFT || sprite->animation() == MOVE_LEFT) {
		bullets[id_bullet]->setDirection(glm::vec2(-1.0, 0.0));
		sprite->changeAnimation(PUNCH_LEFT);
	}
	if (sprite->animation() == STAND_RIGHT || sprite->animation() == MOVE_RIGHT) {
		bullets[id_bullet]->setDirection(glm::vec2(1.0, 0.0));
		sprite->changeAnimation(PUNCH_RIGHT);
	}
	if (sprite->animation() == STAND_UP || sprite->animation() == MOVE_UP) {
		bullets[id_bullet]->setDirection(glm::vec2(0.0, -1.0));
		sprite->changeAnimation(PUNCH_UP);
	}
	if (sprite->animation() == STAND_DOWN || sprite->animation() == MOVE_DOWN) {
		bullets[id_bullet]->setDirection(glm::vec2(0.0, 1.0));
		sprite->changeAnimation(PUNCH_DOWN);
	}
	bullets[id_bullet]->setActive();
}

bool Gun::can_attack() {
	bool r = false;
	for (int i = 0; i < (int)bullets.size(); ++i)
		r = r || !bullets[i]->isActive();
	return r && attackCooldownTimer <= 0;
}

void Gun::changeAnimation(int animationID) {
	if (sprite->animation() != animationID)
		sprite->changeAnimation(animationID);
}

void Gun::hit(Character& enemy) {
	for(auto b : bullets)
		b->setTarget(enemy);

}

void Gun::ildeAnimation() {
	if ((sprite->animation() == MOVE_LEFT) || (sprite->animation() == PUNCH_LEFT))
		sprite->changeAnimation(STAND_LEFT);
	else if ((sprite->animation() == MOVE_RIGHT) || (sprite->animation() == PUNCH_RIGHT))
		sprite->changeAnimation(STAND_RIGHT);
	else if ((sprite->animation() == MOVE_UP) || (sprite->animation() == PUNCH_UP))
		sprite->changeAnimation(STAND_UP);
	else if ((sprite->animation() == MOVE_DOWN) || (sprite->animation() == PUNCH_DOWN))
		sprite->changeAnimation(STAND_DOWN);
}

void Gun::update(int deltaTime) {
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
	for (auto b : bullets) {
		if (b->isActive())
			b->update(deltaTime);
	}
}

void Gun::render(glm::mat4 modelview, ShaderProgram& shaderProgram) {
	for (auto b : bullets) {
		if (b->isActive())
			b->render(modelview,shaderProgram);
	}
}