#include <iostream>
#include <cmath>
#include "SceneMenuEnd.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Game.h"

SceneMenuEnd::SceneMenuEnd() : Scene()
{
	ui = NULL;
}

SceneMenuEnd::~SceneMenuEnd()
{
	if (ui != NULL)
		delete ui;
}

void SceneMenuEnd::init(Player* player)
{
	initShaders();
	ui = UI::createUI("levels/menuCredits.txt", texProgram);
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;

}

void SceneMenuEnd::update(int deltaTime)
{
	currentTime += deltaTime;
	ui->update(deltaTime);
	if (Game::instance().getKey(GLFW_KEY_Z))
	{
		Game::instance().keyReleased(GLFW_KEY_Z);
		Game::instance().reset();
	}
}

void SceneMenuEnd::render()
{
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	ui->render(modelview, projection);
}