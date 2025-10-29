#ifndef _PLAYER_INCLUDE
#define _PLAYER_INCLUDE


#include "Sprite.h"
#include "TileMap.h"
#include "Character.h"
#include "Fist.h"
#include "Gun.h"

#define PLAYER_SPRITE_SIZE_X 32
#define PLAYER_SPRITE_SIZE_Y 32

#define PLAYER_COLISION_SIZE_X 16
#define PLAYER_COLISION_SIZE_Y 16

#define PLAYER_SPEED 10


// Player is basically a Sprite that represents the player. As such it has
// all properties it needs to track its movement, jumping, and collisions.


class Player : public Character
{

public:
	void init(ShaderProgram& shaderProgram) override;
	void update(int deltaTime) override;
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram) override;
	void GetGun();
	void GetRations();
	void heal();
	
	void setEnemy(Character& enemy);
	void changeWeapon(Weapon& new_weapon);
	void takeDamage(int damage) override;
	void takeDamage() { takeDamage(10); };
	string GetItem() { return currentItem; }

private:
	enum class Facing { Left, Right, Up, Down };
	void applyFacingAnimation();
	Facing facing;
	bool isMoving = false;

	void EquipGun();
	void EquipFist();

	std::vector<Character*> enemies;
	Weapon* currentWeapon;
	Fist* fist;
	Gun* gun;
	bool invincible = false;
	int invincibleTimer =0;
	int invincibleDuration =100;
	bool hasGun = false;
	bool hasRations = false;
	string currentItem;
	int healTimer = 0;
	int healDuration = 500;
	bool godMode = false;
};


#endif // _PLAYER_INCLUDE









