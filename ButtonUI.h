#ifndef _BUTTONUI_INCLUDE
#define _BUTTONUI_INCLUDE

#include "Sprite.h"
#include "TileMap.h"
#include "Text.h"

class ButtonUI
{
public:
	ButtonUI();
	~ButtonUI();

	void init(const string& text_content, const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram,
		float horizontal_icon_tile = 0.f, float vertical_icon_tile = 0.f,
		float horizontal_indicator_tile = 0.f, float vertical_indicator_tile = 0.f,
		int iconWidth = 16, int iconHeight = 16, int indicatorWidth = 16, int indicatorHeight = 16);

	void render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	void select() { selected = true; };
	void unselect() { selected = false; };
	bool isSelected() const { return selected; }

private:
	Texture spritesheet;
	Sprite* spriteIcon;
	Sprite* spriteIndicator;
	Text* text;
	bool selected;
	glm::ivec2 posButton;
};
#endif
