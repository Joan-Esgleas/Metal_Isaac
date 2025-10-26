#ifndef _PICKUP_INCLUDE
#define _PICKUP_INCLUDE

#include "Sprite.h"
#include "TileMap.h"
#include "Player.h"

class PickUp
{
public:
	void init(glm::vec2 position, string spriteFile ,glm::vec2 colision_Size, glm::vec2 sprite_Size,
			Player* player, void(Player::* action)(), ShaderProgram& shaderProgram);
	void update(int deltaTime);
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram);
	void enable();
	void disable();

private:
	Player* player;
	Sprite* sprite;
	Texture spritesheet;
	glm::vec2 position;
	glm::vec2 colision_Size;
	glm::vec2 sprite_Size;
	bool isEnabled;
	void (Player::* action)();
};
#endif
