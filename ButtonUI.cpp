#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include <vector>
#include "ButtonUI.h"
#include "Game.h"

ButtonUI::ButtonUI()
{
	spriteIcon = NULL;
	text = NULL;
	spriteIndicator = NULL;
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

void ButtonUI::init(const string& text_content, const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram,
	float horizontal_icon_tile, float vertical_icon_tile,
	float horizontal_indicator_tile, float vertical_indicator_tile,
	int iconWidth, int iconHeight, int indicatorWidth, int indicatorHeight)
{
	selected = false;

	text = new Text();

	spritesheet.loadFromFile("images/bub.png", TEXTURE_PIXEL_FORMAT_RGBA);
	spriteIndicator = Sprite::createSprite(glm::ivec2(indicatorWidth, indicatorHeight), glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
	spriteIndicator->setNumberAnimations(1);
	spriteIndicator->addKeyframe(0, glm::vec2(horizontal_indicator_tile, vertical_indicator_tile));
	spriteIndicator->setPosition(glm::vec2(float(tileMapPos.x + posButton.x), float(tileMapPos.y + posButton.y)));

	spritesheet.loadFromFile("images/bub.png", TEXTURE_PIXEL_FORMAT_RGBA);
	spriteIcon = Sprite::createSprite(glm::ivec2(iconWidth, iconHeight), glm::vec2(0.25, 0.25), &spritesheet, &shaderProgram);
	spriteIcon->setNumberAnimations(1);
	spriteIcon->addKeyframe(0, glm::vec2(horizontal_icon_tile, vertical_icon_tile));
	spriteIcon->setPosition(glm::vec2(float(tileMapPos.x + posButton.x + indicatorWidth), float(tileMapPos.y + posButton.y)));
	text->init(text_content);
	text->setPosition(glm::vec2(float(tileMapPos.x + posButton.x + indicatorWidth + indicatorWidth), float(tileMapPos.y + posButton.y + max(iconHeight/2,indicatorHeight/2))));
}


void ButtonUI::render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection) {
	if (selected) {
		spriteIndicator->render(modelview);
	}
	spriteIcon->render(modelview);
	text->render(size, color, modelview, projection);
}