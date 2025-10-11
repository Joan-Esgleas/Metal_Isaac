#include <iostream>
#include <cmath>
#include "SceneMenuIni.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Game.h"

SceneMenuIni::SceneMenuIni() : Scene()
{
	ui = NULL;
}

SceneMenuIni::~SceneMenuIni()
{
	if (ui != NULL)
		delete ui;
}

void SceneMenuIni::init(Player* player)
{
	initShaders();
	ui = UI::createUI("levels/menuIni.txt", texProgram);
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;
	ui->getButtons()[0]->setAction([]() { Game::instance().buttonStart(); });
	ui->getButtons()[1]->setAction([]() { Game::instance().buttonQuit(); });

	selectedButton = 0;
	ui->getButtons()[selectedButton]->select();
}

void SceneMenuIni::update(int deltaTime)
{
	currentTime += deltaTime;
	ui->update(deltaTime);
	if (Game::instance().getKey(GLFW_KEY_LEFT) 
		|| Game::instance().getKey(GLFW_KEY_A))
	{
		Game::instance().keyReleased(GLFW_KEY_LEFT);
		Game::instance().keyReleased(GLFW_KEY_A);
		ui->getButtons()[selectedButton]->unselect();
		selectedButton = (selectedButton + 1) % ui->getButtons().size();
		ui->getButtons()[selectedButton]->select();
	}
	else if (Game::instance().getKey(GLFW_KEY_RIGHT) 
		|| Game::instance().getKey(GLFW_KEY_D))
	{
		Game::instance().keyReleased(GLFW_KEY_RIGHT);
		Game::instance().keyReleased(GLFW_KEY_D);
		ui->getButtons()[selectedButton]->unselect();
		selectedButton = (selectedButton + 1) % ui->getButtons().size();
		ui->getButtons()[selectedButton]->select();
	}
	else if (Game::instance().getKey(GLFW_KEY_UP) 
		|| Game::instance().getKey(GLFW_KEY_W))
	{
		Game::instance().keyReleased(GLFW_KEY_UP);
		Game::instance().keyReleased(GLFW_KEY_W);
		ui->getButtons()[selectedButton]->unselect();
		selectedButton = (selectedButton + 1) % ui->getButtons().size();
		ui->getButtons()[selectedButton]->select();
	}
	else if (Game::instance().getKey(GLFW_KEY_DOWN) 
		|| Game::instance().getKey(GLFW_KEY_S))
	{
		Game::instance().keyReleased(GLFW_KEY_DOWN);
		Game::instance().keyReleased(GLFW_KEY_S);
		ui->getButtons()[selectedButton]->unselect();
		selectedButton = (selectedButton + 1) % ui->getButtons().size();
		ui->getButtons()[selectedButton]->select();
	}
	else if (Game::instance().getKey(GLFW_KEY_Z))
	{
		Game::instance().keyReleased(GLFW_KEY_Z);
		for(auto button : ui->getButtons()) {
			if (button->isSelected()) {
				auto action = button->getAction();
				if (action)
					((void (*)(void))action)();
			}
		}
	}
}

void SceneMenuIni::render()
{
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	ui->render(modelview, projection);
}