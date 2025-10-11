#ifndef _UI_INCLUDE
#define _UI_INCLUDE


#include <glm/glm.hpp>
#include <vector>
#include "Text.h"
#include "ButtonUI.h"
#include "Texture.h"
#include "ShaderProgram.h"

class UI
{
private:
	UI(const string& levelFile, ShaderProgram& program);

public:
	static UI* createUI(const string& levelFile, ShaderProgram& program);
	
	~UI();
	
	void render(glm::mat4 modelview, glm::mat4 projection) const;
	void free();
	void show() { showUI = true; }
	void hide() { showUI = false; }
	std::vector<ButtonUI*>& getButtons() { return buttons; }

	void update(int deltaTime);

private:
	bool loadUI(const string& levelFile);
	void prepareArrays();

private:
	GLuint vao;
	GLuint vbo;
	GLint posLocation, texCoordLocation;
	int nTiles;
	glm::ivec2 UISize, tilesheetSize;
	int tileSize, blockSize;
	Texture tilesheet;
	glm::vec2 tileTexSize;
	int* background;
	std::vector<Text*> texts;
	std::vector<ButtonUI*> buttons;
	ShaderProgram* program;
	bool showUI;
};
#endif