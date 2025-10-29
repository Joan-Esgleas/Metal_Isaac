#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include "Player.h"
#include "Game.h"
#include "Audio.h"


void Player::init(ShaderProgram &shaderProgram)
{
	colision_size.x =32;
	colision_size.y =32;

	health =100;
	movement_speed =2;

	invincible = false;
	invincibleTimer =0;
	invincibleDuration =200;
	healTimer = 0;
	healDuration = 800;

	godMode = false;

	hasGun = false;
	hasRations = false;
	currentItem = "";

	facing = Facing::Down;
	isMoving = false;

	fist = new Fist();
	fist->init(shaderProgram);
	fist->setCollision(colision_size);
	gun = new Gun();
	gun->init(shaderProgram);

	currentWeapon = fist;

	sprite_size = currentWeapon->GetSpriteSize();
	color = currentWeapon->GetColor();
	spritesheet = currentWeapon->GetSpritesheet();
	sprite = currentWeapon->GetSprite();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Player::update(int deltaTime)
{
	if (invincible) {
		invincibleTimer -= deltaTime;
		if (invincibleTimer <=0) {
			invincible = false;
			invincibleTimer =0;
		}
	}
	healTimer -= deltaTime;
	if (healTimer <= 0) healTimer = 0;

	color = invincible ? glm::fvec4(1.0f,0.0f,0.0f,1.0f) : glm::fvec4(1.0f,1.0f,1.0f,1.0f);

	if (Game::instance().getKey(GLFW_KEY_C)) {
		if (currentItem == "") {
			if(hasGun) currentItem = "Gun";
			else if (hasRations) currentItem = "Rations";
		}
		else if (currentItem == "Gun") {
			if(hasRations) currentItem = "Rations";
			else currentItem = "";
		}
		else if (currentItem == "Rations") {
			currentItem = "";
		}
		Game::instance().keyReleased(GLFW_KEY_C);
	}
	if (currentItem == "Gun" and currentWeapon->can_attack()) EquipGun();
	if (currentItem != "Gun" and currentWeapon->can_attack()) EquipFist();

	isMoving = false;

	if(Game::instance().getKey(GLFW_KEY_LEFT) || Game::instance().getKey(GLFW_KEY_A))
	{
		facing = Facing::Left;
		isMoving = true;
		currentWeapon->changeAnimation(4);
		position.x -= movement_speed;
		if(map->collisionMoveLeft(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x += movement_speed;
			currentWeapon->changeAnimation(0);
			isMoving = false;
		}
	}
	else if(Game::instance().getKey(GLFW_KEY_RIGHT) || Game::instance().getKey(GLFW_KEY_D))
	{
		facing = Facing::Right;
		isMoving = true;
		currentWeapon->changeAnimation(5);
		position.x += movement_speed;
		if(map->collisionMoveRight(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x -= movement_speed;
			currentWeapon->changeAnimation(1);
			isMoving = false;
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_UP) || Game::instance().getKey(GLFW_KEY_W))
	{
		facing = Facing::Up;
		isMoving = true;
		currentWeapon->changeAnimation(6);
		position.y -= movement_speed;
		if (map->collisionMoveUp(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y += movement_speed;
			currentWeapon->changeAnimation(2);
			isMoving = false;
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_DOWN) || Game::instance().getKey(GLFW_KEY_S))
	{
		facing = Facing::Down;
		isMoving = true;
		currentWeapon->changeAnimation(7);
		position.y += movement_speed;
		if (map->collisionMoveDown(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y -= movement_speed;
			currentWeapon->changeAnimation(3);
			isMoving = false;
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_Z))
	{
		if (currentWeapon->can_attack()) {
			EquipFist();
			currentWeapon->setTileMap(map);
			applyFacingAnimation();
			if (currentWeapon == gun) Audio::PlayOneShot("audio/tear_fire.wav",0.5f);
			currentWeapon->attack();
			for (auto enemy : enemies) {
				currentWeapon->hit(*enemy);
			}
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_X))
	{
		if (currentWeapon->can_attack()) {
			if (currentItem == "Gun") {
				EquipGun();
				currentWeapon->setTileMap(map);
				applyFacingAnimation();
				if (currentWeapon == gun) Audio::PlayOneShot("audio/tear_fire.wav", 0.5f);
				currentWeapon->attack();
				for (auto enemy : enemies) {
					currentWeapon->hit(*enemy);
				}
			}
			if (currentItem == "Rations") {
				heal();
			}
		}
	}
	else
	{
		currentWeapon->ildeAnimation();
	}
	if (Game::instance().getKey(GLFW_KEY_G)) {
		godMode = !godMode;
		Game::instance().keyReleased(GLFW_KEY_G);
	}
	if (Game::instance().getKey(GLFW_KEY_H)) {
		health = 100;
		Game::instance().keyReleased(GLFW_KEY_H);
	}
	if (Game::instance().getKey(GLFW_KEY_I)) {
		GetGun();
		GetRations();
		Game::instance().keyReleased(GLFW_KEY_I);
	}
	if (Game::instance().getKey(GLFW_KEY_K)) {
		//Game::instance().reset();
		Game::instance().changeScene(new SceneInt01(), glm::ivec2(13 * map->getTileSize(), 20 * map->getTileSize()));
		Game::instance().keyReleased(GLFW_KEY_K);
	}
	if (Game::instance().getKey(GLFW_KEY_B)) {
		Game::instance().changeScene(new SceneInt18(), glm::ivec2(13 * map->getTileSize(), 20 * map->getTileSize()));
		Game::instance().keyReleased(GLFW_KEY_B);
	}
	sprite->update(deltaTime);
	gun->update(deltaTime);
	if(currentWeapon != gun)currentWeapon->update(deltaTime);
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Player::setEnemy(Character& enemy){
	enemies.push_back(&enemy);
}

void Player::changeWeapon(Weapon& new_weapon) {
	currentWeapon = &new_weapon;
	sprite_size = currentWeapon->GetSpriteSize();
	color = currentWeapon->GetColor();
	spritesheet = currentWeapon->GetSpritesheet();
	sprite = currentWeapon->GetSprite();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
	applyFacingAnimation();
}

void Player::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
	shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
	sprite->render(modelview);
	gun->render(modelview,shaderProgram);
}

void Player::heal() {
	if (healTimer > 0) return;
	health = (health+20);
	if (health > 100) health = 100;
	healTimer = healDuration;

}

void Player::GetGun() {
	hasGun = true;
	EquipGun();
}

void Player::GetRations() {
	hasRations = true;
	currentItem = "Rations";
}

void Player::EquipGun() {
	currentWeapon = gun;
	sprite_size = currentWeapon->GetSpriteSize();
	color = currentWeapon->GetColor();
	spritesheet = currentWeapon->GetSpritesheet();
	sprite = currentWeapon->GetSprite();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
	applyFacingAnimation();
}

void Player::EquipFist() {
	currentWeapon = fist;
	sprite_size = currentWeapon->GetSpriteSize();
	color = currentWeapon->GetColor();
	spritesheet = currentWeapon->GetSpritesheet();
	sprite = currentWeapon->GetSprite();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
	applyFacingAnimation();
}

void Player::applyFacingAnimation()
{
	switch (facing)
	{
	case Facing::Left:
		currentWeapon->changeAnimation(isMoving ?4 :0);
		break;
	case Facing::Right:
		currentWeapon->changeAnimation(isMoving ?5 :1);
		break;
	case Facing::Up:
		currentWeapon->changeAnimation(isMoving ?6 :2);
		break;
	case Facing::Down:
	default:
		currentWeapon->changeAnimation(isMoving ?7 :3);
		break;
	}
}


void Player::takeDamage(int damage) {
	if (invincible)
		return;

	Character::takeDamage(damage);
	invincible = true;
	invincibleTimer = invincibleDuration;
	Audio::PlayOneShot("audio/hurt_grunt.wav",0.5f);
	if (godMode) health += damage;
	if (health <= 0) Game::instance().reset();
}