#ifndef _BULLET_INCLUDE
#define _BULLET_INCLUDE

#include "Sprite.h"
#include "TileMap.h"
#include "Character.h"
#include <vector>

class Bullet
{
public:
	void init(ShaderProgram& shaderProgram);
	void setTarget(Character& target);
	void update(int deltatime);
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram);
	void setTileMap(TileMap* tileMap);
	void setActive() { active = true; };
	void setInactive() { active = false; };
	bool isActive() { return active; };
	void setPosition(glm::vec2 pos) { position = pos; };
	void setDirection(glm::vec2 dir) { direction = dir; };
	glm::ivec2 getPosition() { return position; };


private:
	bool check_colision_target_left(Character& target);
	bool check_colision_target_right(Character& target);
	bool check_colision_target_up(Character& target);
	bool check_colision_target_down(Character& target);
	bool check_colision_target(Character& target);

	bool active;

	glm::vec2 direction;
	glm::vec2 position;
	float speed;
	int damage;
	std::vector<Character*> targets;

	Texture spritesheet;
	Sprite* sprite;
	TileMap* map;
	glm::ivec2 sprite_size;
	glm::ivec2 colision_size;
	glm::fvec4 color;
};
#endif // _PLAYER_INCLUDE
