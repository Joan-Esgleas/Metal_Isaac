#ifndef _CHARACTER_INCLUDE
#define _CHARACTER_INCLUDE

#include "Sprite.h"
#include "TileMap.h"


class Character
{
public:
	virtual ~Character();
	virtual void init(ShaderProgram& shaderProgram) = 0;
	virtual void update(int deltaTime) = 0;
	virtual void render(glm::mat4 modelview, ShaderProgram& shaderProgram) = 0;

	virtual void setTileMap(TileMap* tileMap);
	virtual void setPosition(const glm::vec2& pos);
	virtual void takeDamage(int damage);
	virtual bool mapCollider(glm::vec2 pos, glm::vec2 size);
	glm::vec2 GetPosition() { return position; }
	glm::ivec2 GetColisionSize() { return colision_size; }
	glm::ivec2 GetSpriteSize() { return sprite_size; }
	int GetHealth() { return health; }
protected:
	glm::vec2 position;
	Texture spritesheet;
	Sprite* sprite;
	TileMap* map;
	glm::ivec2 sprite_size;
	glm::ivec2 colision_size;
	glm::fvec4 color;
	float movement_speed;
	int health;
};
#endif

