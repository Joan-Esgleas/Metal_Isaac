#ifndef _BUTTONUI_INCLUDE
#define _BUTTONUI_INCLUDE

#include <GL/glew.h>
#include "Sprite.h"
#include "TileMap.h"
#include "Text.h"

class ButtonUI
{
public:
	ButtonUI();
	~ButtonUI();

	void init(const string& text_content, const string& tilefile, const glm::ivec2& tileMapPos, ShaderProgram& shaderProgram,
		int iconTile, int indicatorTile,
		glm::vec2 iconSize, glm::vec2 indicatorSize);

	void render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	void select() { selected = true; };
	void unselect() { selected = false; };
	void setAction(void* action) { this->action = action; }
	void* getAction() const { return action; }
	bool isSelected() const { return selected; }

private:
	Texture spritesheet;
	Sprite* spriteIcon;
	Sprite* spriteIndicator;
	Text* text;
	bool selected;
	glm::ivec2 posButton;
	void* action;
};
#endif
