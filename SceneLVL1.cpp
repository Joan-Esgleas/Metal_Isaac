#include <iostream>
#include <cmath>
#include "SceneLVL1.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Game.h"

SceneLVL1::SceneLVL1() : Scene()
{
	map = NULL;
	player = NULL;
	ui = NULL;
	soldiers.clear();
}

SceneLVL1::~SceneLVL1() 
{
	if (map != NULL)
		delete map;
	if (player != NULL)
		delete player;
	if (ui != NULL)
		delete ui;

	for (auto soldier : soldiers) {
		if (soldier != NULL)
			delete soldier;
	}
	soldiers.clear();
}

void SceneLVL1::init(Player* player)
{
	initShaders();
	map = TileMap::createTileMap("levels/level01.txt", texProgram);
	ui = UI::createUI("levels/menuLVL.txt", texProgram);
	this->player = player;
	this->player->init(texProgram);
	this->player->setPosition(glm::vec2(4 * map->getTileSize(), 25 * map->getTileSize()));
	this->player->setTileMap(map);

	createSoldiersFromMap();
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;

    pickup.init(glm::vec2(4 * map->getTileSize(), 15 * map->getTileSize()), 
                "images/collectibles_045_yumheart.png", 
                glm::vec2(16, 16), 
                glm::vec2(32, 32), 
                player, 
                &Player::GetGun,
                texProgram);
}

void SceneLVL1::createSoldiersFromMap()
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
		soldiers.push_back(soldier);
		player->setEnemy(*soldier);
	}
}

void SceneLVL1::update(int deltaTime)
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

	// Update the PickUp object
    pickup.update(deltaTime);
}

void SceneLVL1::render()
{
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	map->render();
	for (auto soldier : soldiers) {
		soldier->render(modelview,texProgram);
	}

	// Render the PickUp object
	pickup.render(modelview, texProgram);

	player->render(modelview,texProgram);
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	ui->render(modelview, projection);
}