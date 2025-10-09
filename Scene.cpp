#include <iostream>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "Scene.h"
#include "Game.h"


#define SCREEN_X 0
#define SCREEN_Y 0


Scene::Scene()
{
	map = NULL;
	player = NULL;
}

Scene::~Scene()
{
	if (map != NULL)
		delete map;
	if (player != NULL)
		delete player;

	for (auto soldier : soldiers) {
		if (soldier != NULL)
			delete soldier;
	}
	soldiers.clear();
}


void Scene::init(string levelFile, glm::ivec2 playerInitPos)
{
	initShaders();
	map = TileMap::createTileMap(levelFile, glm::vec2(SCREEN_X, SCREEN_Y), texProgram);
	player = new Player();
	player->init(glm::ivec2(SCREEN_X, SCREEN_Y), texProgram);
	player->setPosition(glm::vec2(playerInitPos.x * map->getTileSize(), playerInitPos.y * map->getTileSize()));
	player->setTileMap(map);
	createSoldiersFromMap();
	createTextsFromMap();
	projection = glm::ortho(0.f, float(SCREEN_WIDTH), float(SCREEN_HEIGHT), 0.f);
	currentTime = 0.0f;
}

void Scene::changeScene(string levelFile, glm::ivec2 playerInitPos) {
	map = TileMap::createTileMap(levelFile, glm::vec2(SCREEN_X, SCREEN_Y), texProgram);
	player->setPosition(glm::vec2(playerInitPos.x * map->getTileSize(), playerInitPos.y * map->getTileSize()));
	player->setTileMap(map);
	createTextsFromMap();
	createSoldiersFromMap();
}

void Scene::createSoldiersFromMap()
{
	std::vector<glm::ivec2> enemyPositions = map->getEnemyPositions();
	soldiers.clear();
	for (const auto& pos : enemyPositions)
	{
		Soldier* soldier = new Soldier();
		soldier->init(glm::ivec2(SCREEN_X, SCREEN_Y), texProgram, *player);
		soldier->setPosition(glm::vec2(pos.x * map->getTileSize(), pos.y * map->getTileSize()));
		soldier->setTileMap(map);
		soldiers.push_back(soldier);
	}
}

void Scene::update(int deltaTime)
{
	currentTime += deltaTime;
	player->update(deltaTime);

	for (auto soldier : soldiers) {
		soldier->update(deltaTime);
	}
}

void Scene::createTextsFromMap()
{
	std::vector<std::pair<glm::ivec2, std::string>> textData = map->getTextPositions();

	for (auto text : texts) {
		if (text != NULL)
			delete text;
	}
	texts.clear();

	for (const auto& data : textData) {
		Text* text = new Text();
		if (text->init(data.second)) {
			text->setPosition(glm::vec2(data.first.x * map->getTileSize(), data.first.y * map->getTileSize()));
			texts.push_back(text);
		}
		else {
			delete text;
		}
	}
}

void Scene::render()
{
	texProgram.use();
	texProgram.setUniformMatrix4f("projection", projection);
	texProgram.setUniform4f("color", 1.0f, 1.0f, 1.0f, 1.0f);
	texProgram.setUniformMatrix4f("modelview", modelview);
	texProgram.setUniform2f("texCoordDispl", 0.f, 0.f);
	map->render();
	for (auto soldier : soldiers) {
		soldier->render(modelview);
	}
	player->render(modelview);
	for (auto text : texts) {
		text->render(16, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), modelview, projection);
	}
}

void Scene::initShaders()
{
	Shader vShader, fShader;

	vShader.initFromFile(VERTEX_SHADER, "shaders/texture.vert");
	if (!vShader.isCompiled()) {
		cout << "Vertex Shader Error" << endl;
		cout << "" << vShader.log() << endl << endl;
	}
	fShader.initFromFile(FRAGMENT_SHADER, "shaders/texture.frag");
	if (!fShader.isCompiled())
	{
		cout << "Fragment Shader Error" << endl;
		cout << "" << fShader.log() << endl << endl;
	}
	texProgram.init();
	texProgram.addShader(vShader);
	texProgram.addShader(fShader);
	texProgram.link();
	if (!texProgram.isLinked())
	{
		cout << "Shader Linking Error" << endl;
		cout << "" << texProgram.log() << endl << endl;
	}
	texProgram.bindFragmentOutput("outColor");
	vShader.free();
	fShader.free();
}

void Scene::resize(int width, int height)
{
	const float VIRTUAL_WIDTH = SCREEN_WIDTH;
	const float VIRTUAL_HEIGHT = SCREEN_HEIGHT;
	float windowAspect = float(width) / float(height);
	float virtualAspect = VIRTUAL_WIDTH / VIRTUAL_HEIGHT;

	float viewWidth = VIRTUAL_WIDTH;
	float viewHeight = VIRTUAL_HEIGHT;

	if (windowAspect > virtualAspect) {
		viewWidth = VIRTUAL_HEIGHT * windowAspect;
		projection = glm::ortho(0.f, viewWidth, VIRTUAL_HEIGHT, 0.f);
	}
	else {
		viewHeight = VIRTUAL_WIDTH / windowAspect;
		projection = glm::ortho(0.f, VIRTUAL_WIDTH, viewHeight, 0.f);
	}

	float offsetX = (viewWidth - VIRTUAL_WIDTH) * 0.5f;
	float offsetY = (viewHeight - VIRTUAL_HEIGHT) * 0.5f;

	modelview = glm::translate(glm::mat4(1.0f), glm::vec3(offsetX, offsetY, 0.0f));

	glViewport(0, 0, width, height);
}


