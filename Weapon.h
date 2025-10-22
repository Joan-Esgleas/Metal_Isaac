#ifndef _WEAPON_INCLUDE
#define _WEAPON_INCLUDE

#include "Sprite.h"
#include "TileMap.h"
#include "Character.h"

class Weapon
{
public:
	virtual ~Weapon() = default;
	virtual void init(ShaderProgram& shaderProgram) = 0;
	virtual void update(int deltaTime) = 0;
	virtual bool can_attack() = 0;
	virtual void hit(Character& enemy) = 0;
	virtual void changeAnimation(int animationID) = 0;
	virtual void ildeAnimation() = 0;
	virtual void attack() = 0;
	virtual void render(glm::mat4 modelview, ShaderProgram& shaderProgram) {};
	void setTileMap(TileMap* tileMap) { map = tileMap; };


	glm::ivec2 GetSpriteSize() { return sprite_size; };
	glm::fvec4 GetColor() { return color; };
	Texture GetSpritesheet() { return spritesheet; };
	Sprite* GetSprite() { return sprite; };
protected:
	Texture spritesheet;
	Sprite* sprite;
	TileMap* map;
	glm::ivec2 sprite_size;
	glm::fvec4 color;
	int damage;
	int attackCooldown;
	int attackCooldownTimer;
	int attackAnimDuration;
	int attackAnimTimer;
};
#endif
