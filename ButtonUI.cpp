#include <cmath>
#include <iostream>
#include <vector>
#include "ButtonUI.h"
#include "Game.h"

ButtonUI::ButtonUI()
{
	spriteIcon = NULL;
	text = NULL;
	spriteIndicator = NULL;
	action = NULL;
	selected = false;
}

ButtonUI::~ButtonUI()
{
	if (spriteIcon != NULL)
		delete spriteIcon;
	if (text != NULL)
		delete text;
	if (spriteIndicator != NULL)
		delete spriteIndicator;
	selected = false;
}

void ButtonUI::init(const string& text_content, const string& tilefile, const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram,
	int iconTile, int indicatorTile,
	glm::vec2 iconSize, glm::vec2 indicatorSize)
{
	selected = false;

	text = new Text();

	spritesheet.loadFromFile(tilefile, TEXTURE_PIXEL_FORMAT_RGBA);
	spriteIndicator = Sprite::createSprite(indicatorSize, glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
	spriteIndicator->setNumberAnimations(1);
	spriteIndicator->addKeyframe(0, glm::vec2(float((indicatorTile % 4) * 0.25), float((indicatorTile / 4) * 0.25)));
	spriteIndicator->changeAnimation(0);
	spriteIndicator->setPosition(glm::vec2(float(tileMapPos.x + posButton.x), float(tileMapPos.y + posButton.y)));

	spriteIcon = Sprite::createSprite(iconSize, glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
	spriteIcon->setNumberAnimations(1);
	spriteIcon->addKeyframe(0, glm::vec2(float((iconTile % 4) * 0.25), float((iconTile / 4) * 0.25)));
	spriteIcon->changeAnimation(0);
	spriteIcon->setPosition(glm::vec2(float(tileMapPos.x + posButton.x + indicatorSize.x), float(tileMapPos.y + posButton.y)));
	
	text->init(text_content);
	text->setPosition(glm::vec2(float(tileMapPos.x + posButton.x + iconSize.x + indicatorSize.x), float(tileMapPos.y + posButton.y + max(iconSize.y/2,indicatorSize.y))));
}


void ButtonUI::render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection) {
	if (selected) {
		spriteIndicator->render(modelview);
	}
	spriteIcon->render(modelview);
	text->render(size, color, modelview, projection);
}