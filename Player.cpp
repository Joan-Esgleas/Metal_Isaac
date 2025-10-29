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
	sprite->update(deltaTime);

	if (invincible) {
		invincibleTimer -= deltaTime;
		if (invincibleTimer <=0) {
			invincible = false;
			invincibleTimer =0;
		}
	}
	color = invincible ? glm::fvec4(1.0f,0.0f,0.0f,1.0f) : glm::fvec4(1.0f,1.0f,1.0f,1.0f);

	if (Game::instance().getKey(GLFW_KEY_Z)) //Ataque puño
	{
		if (currentWeapon->can_attack()) {
			currentWeapon->setTileMap(map);
			if(currentWeapon == gun) Audio::PlayOneShot("audio/tear_fire.wav", 0.5f);
			currentWeapon->attack();
			for (auto enemy : enemies) {
				currentWeapon->hit(*enemy);
			}

		}
	}
	else if (Game::instance().getKey(GLFW_KEY_X)) //Usar objeto equipado
	{
	}
	else if (Game::instance().getKey(GLFW_KEY_C)) //Cambiar objeto equipado
	{
	}
	else if (Game::instance().getKey(GLFW_KEY_G)) //Godmode
	{
		//if (godmode) godmode = false;
		//else godmode  true;
	}
	else if (Game::instance().getKey(GLFW_KEY_H)) //Curar toda la vida
	{
		//Player health = 100
	}
	else if (Game::instance().getKey(GLFW_KEY_I)) //Obtener todos los items
	{
		//Obtener todos los objetos
		//GetGun();
	}
	else if (Game::instance().getKey(GLFW_KEY_K)) //Teleport primera pantalla interior
	{
		Game::instance().changeScene(new SceneInt09(), glm::ivec2(13 * map->getTileSize(), 20 * map->getTileSize()));
	}
	else if (Game::instance().getKey(GLFW_KEY_B)) //Teleport pantalla boss
	{
		Game::instance().changeScene(new SceneInt18(), glm::ivec2(13 * map->getTileSize(), 20 * map->getTileSize()));
	}
	else if(Game::instance().getKey(GLFW_KEY_LEFT) || Game::instance().getKey(GLFW_KEY_A))
	{
		currentWeapon->changeAnimation(4);
		position.x -= movement_speed;
		if(map->collisionMoveLeft(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x += movement_speed;
			currentWeapon->changeAnimation(0);
		}
	}
	else if(Game::instance().getKey(GLFW_KEY_RIGHT) || Game::instance().getKey(GLFW_KEY_D))
	{
		currentWeapon->changeAnimation(5);
		position.x += movement_speed;
		if(map->collisionMoveRight(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.x -= movement_speed;
			currentWeapon->changeAnimation(1);
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_UP) || Game::instance().getKey(GLFW_KEY_W))
	{
		currentWeapon->changeAnimation(6);
		position.y -= movement_speed;
		if (map->collisionMoveUp(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y += movement_speed;
			currentWeapon->changeAnimation(2);
		}
	}
	else if (Game::instance().getKey(GLFW_KEY_DOWN) || Game::instance().getKey(GLFW_KEY_S))
	{
		currentWeapon->changeAnimation(7);
		position.y += movement_speed;
		if (map->collisionMoveDown(position, glm::ivec2(colision_size.x, colision_size.y)))
		{
			position.y -= movement_speed;
			currentWeapon->changeAnimation(3);
		}
	}
	else
	{
		currentWeapon->ildeAnimation();
	}
	currentWeapon->update(deltaTime);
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
}

void Player::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
	shaderProgram.setUniform4f("color", color.r, color.g, color.b, color.a);
	sprite->render(modelview);
	currentWeapon->render(modelview,shaderProgram);
}

void Player::heal() {
	health = (health+20)%100;
}

void Player::GetGun() {
	currentWeapon = gun;
	sprite_size = currentWeapon->GetSpriteSize();
	color = currentWeapon->GetColor();
	spritesheet = currentWeapon->GetSpritesheet();
	sprite = currentWeapon->GetSprite();
	sprite->setPosition(glm::vec2(float(position.x), float(position.y)));
}

void Player::takeDamage(int damage) {
	if (invincible)
		return;

	Character::takeDamage(damage);
	invincible = true;
	invincibleTimer = invincibleDuration;
	Audio::PlayOneShot("audio/hurt_grunt.wav",0.5f);
}