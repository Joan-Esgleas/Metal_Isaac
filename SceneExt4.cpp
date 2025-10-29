#include <iostream>
#include <cmath>
#include "SceneExt4.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Game.h"

SceneExt4::SceneExt4() : Scene()
{
	map = NULL;
	player = NULL;
	ui = NULL;
	boss = NULL;
	soldiers.clear();
	dogs.clear();
}

SceneExt4::~SceneExt4() 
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

void SceneExt4::init(Player* player)
{
	initShaders();
	map = TileMap::createTileMap("levels/ext04.txt", texProgram);
	ui = UI::createUI("levels/menuLVL.txt", texProgram);
	this->player = player;
	this->player->init(texProgram);
	this->player->setPosition(glm::vec2(10 * map->getTileSize(), 10 * map->getTileSize()));
	this->player->setTileMap(map);
	createSoldiersFromMap();
	createDogsFromMap();
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;

	
	pickup.init(glm::vec2(9 * map->getTileSize(), 4 * map->getTileSize()),
	"images/collectibles_045_yumheart.png",
	glm::vec2(16,16),
	glm::vec2(32,32),
	player,
	&Player::GetRations,
	texProgram);
}

void SceneExt4::createSoldiersFromMap()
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

void SceneExt4::createDogsFromMap()
{
	dogs.clear();
	for (const auto& pos : map->getDogPositions())
	{
		Dog* dog = new Dog();
		dog->init(texProgram);
		dog->setObjective(*player);
		dog->setPosition(glm::vec2(pos.x * map->getTileSize(), pos.y * map->getTileSize()));
		dog->setTileMap(map);
		dogs.push_back(dog);
		player->setEnemy(*dog);
	}
}

void SceneExt4::checkExitPoints()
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
					if (name == "ext3") Game::instance().changeScene(new SceneExt3(), glm::ivec2(player->getPosition().x, SPAWN_D * map->getTileSize()));
					if (name == "ext5") Game::instance().changeScene(new SceneExt5(), glm::ivec2(player->getPosition().x, SPAWN_U * map->getTileSize()));
				}
			}
		}
	}
}

void SceneExt4::update(int deltaTime)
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
	pickup.update(deltaTime);
	checkExitPoints();
}

void SceneExt4::render()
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
	pickup.render(modelview, texProgram);

	player->render(modelview, texProgram);
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	ui->render(modelview, projection);
}