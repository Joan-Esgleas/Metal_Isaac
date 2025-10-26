#include "PickUp.h"

void PickUp::init(glm::vec2 position, string spriteFile, glm::vec2 colision_Size, glm::vec2 sprite_Size,
                  Player* player, void(Player::* action)(), ShaderProgram& shaderProgram)
{
    this->position = position;
    this->colision_Size = colision_Size;
    this->sprite_Size = sprite_Size;
    this->player = player;
    this->action = action;
	isEnabled = true;

    spritesheet.loadFromFile(spriteFile, TEXTURE_PIXEL_FORMAT_RGBA);
    sprite = Sprite::createSprite(glm::ivec2(sprite_Size.x, sprite_Size.y), glm::vec2(1.0f, 1.0f), &spritesheet, &shaderProgram);
    sprite->setPosition(position);
}

void PickUp::update(int deltaTime)
{
	if (!isEnabled) return;

    glm::vec2 playerPos = player->getPosition();
    glm::vec2 playerSize = player->getColisionSize();

    if (playerPos.x < position.x + colision_Size.x &&
        playerPos.x + playerSize.x > position.x &&
        playerPos.y < position.y + colision_Size.y &&
        playerPos.y + playerSize.y > position.y)
    {
		isEnabled = false;
        (player->*action)();
    }
}

void PickUp::render(glm::mat4 modelview, ShaderProgram& shaderProgram)
{
    if(isEnabled) sprite->render(modelview);
}

void PickUp::enable()
{
	isEnabled = true;
}

void PickUp::disable()
{
	isEnabled = false;
}