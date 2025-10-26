#ifndef _PLAYER_INCLUDE
#define _PLAYER_INCLUDE


#include "Sprite.h"
#include "TileMap.h"

#define PLAYER_SPRITE_SIZE_X 32
#define PLAYER_SPRITE_SIZE_Y 32

#define PLAYER_COLISION_SIZE_X 16
#define PLAYER_COLISION_SIZE_Y 16

#define PLAYER_SPEED 4
#include "Character.h"
#include "Fist.h"
#include "Gun.h"


// Player is basically a Sprite that represents the player. As such it has
// all properties it needs to track its movement, jumping, and collisions.


class Player : public Character
{

public:
	void init(ShaderProgram& shaderProgram) override;
	void update(int deltaTime) override;
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram) override;
	void GetGun();
	void heal();
	

	void setTileMap(TileMap* tileMap);
	void setPosition(const glm::vec2& pos);
	glm::ivec2 getPosition() { return posPlayer; }
	void setEnemy(Character& enemy);
	void changeWeapon(Weapon& new_weapon);
	void takeDamage(int damage) override;

private:

	std::vector<Character*> enemies;
	Weapon* currentWeapon;
	Fist* fist;
	Gun* gun;
	bool invincible = false;
	int invincibleTimer =0;
	int invincibleDuration =100;
};


#endif // _PLAYER_INCLUDE



