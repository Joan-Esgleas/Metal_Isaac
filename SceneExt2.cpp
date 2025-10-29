#include <iostream>
#include <cmath>
#include "SceneExt2.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Game.h"

SceneExt2::SceneExt2() : Scene()
{
	map = NULL;
	player = NULL;
	ui = NULL;
	boss = NULL;
	soldiers.clear();
	dogs.clear();
}

SceneExt2::~SceneExt2() 
{
	if (map != NULL)
		delete map;
	if (player != NULL)
		delete player;
	if (ui != NULL)
		delete ui;
	if (boss != NULL)
		delete boss;

	for (auto soldier : soldiers) {
		if (soldier != NULL)
			delete soldier;
	}
	soldiers.clear();
	for (auto dog : dogs) {
		if (dog != NULL)
			delete dog;
	}
	dogs.clear();
}

void SceneExt2::init(Player* player)
{
	initShaders();
	map = TileMap::createTileMap("levels/ext02.txt", texProgram);
	ui = UI::createUI("levels/menuLVL.txt", texProgram);
	this->player = player;
	this->player->init(texProgram);
	this->player->setPosition(glm::vec2(10 * map->getTileSize(), 10 * map->getTileSize()));
	this->player->setTileMap(map);
	createSoldiersFromMap();
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;
}

void SceneExt2::createSoldiersFromMap()
{
	std::vector<glm::ivec2> enemyPositions = map->getEnemyPositions();
	soldiers.clear();
	for (const auto& pos : enemyPositions)
	{
		Soldier* soldier = new Soldier();
		soldier->init(texProgram);
		soldier->setObjective(*player);
		soldier->setPosition(glm::vec2(pos.x * map->getTileSize(), pos.y * map->getTileSize()));
		soldier->setTileMap(map);
		soldier->changeState(ILDE);
		soldiers.push_back(soldier);
		player->setEnemy(*soldier);
	}
}
void SceneExt2::checkExitPoints()
{
	int px = (int)(player->getPosition().x + 15);
	int py = (int)(player->getPosition().y + 23);
	std::vector<std::pair<std::string, std::pair<int, int>>> exitPositions = map->getExitPositions();
	for (const auto& point : exitPositions)
	{
		std::string name = point.first;
		int eX = point.second.first;
		int eY = point.second.second;

		//std::cout << eX << eY << pX << pY << endl;

		for (int dy = 0; dy < 2; ++dy)
		{
			for (int dx = 0; dx < 2; ++dx)
			{
				int pX = int((px + dx) / map->getTileSize());
				int pY = int((py + dy) / map->getTileSize());
				if (eX == pX && eY == pY)
				{
					if (name == "ext1") Game::instance().changeScene(new SceneExt1(), glm::ivec2(SPAWN_R * map->getTileSize(), player->getPosition().y));
					if (name == "ext3") Game::instance().changeScene(new SceneExt3(), glm::ivec2(player->getPosition().x, SPAWN_U * map->getTileSize()));
				}
			}
		}
	}
}

void SceneExt2::update(int deltaTime)
{
	currentTime += deltaTime;
	player->update(deltaTime);

	for (auto it = soldiers.begin(); it != soldiers.end(); ) {
		if ((*it)->GetHealth() <= 0) {
			it = soldiers.erase(it);
		}
		else {
			(*it)->update(deltaTime);
			++it;
		}
	}
	for (auto it = dogs.begin(); it != dogs.end(); ) {
		if ((*it)->GetHealth() <= 0) {
			it = dogs.erase(it);
		}
		else {
			(*it)->update(deltaTime);
			++it;
		}
	}
	checkExitPoints();
}

void SceneExt2::render()
{
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	map->render();
	for (auto soldier : soldiers) {
		soldier->render(modelview, texProgram);
	}
	for (auto dog : dogs) {
		dog->render(modelview, texProgram);
	}

	// Render the PickUp object
	//pickup.render(modelview, texProgram);

	player->render(modelview, texProgram);
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	ui->render(modelview, projection);
}