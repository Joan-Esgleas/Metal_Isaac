#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Game.h"
#include "Audio.h"


void Game::init()
{
	bPlay = true;
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	windowHeight = SCREEN_HEIGHT;
	windowWidth = SCREEN_WIDTH;
	player = new Player();
	currentScene = new SceneMenuIni();
	currentScene->init(player);

	if (Audio::Init()) {
		Audio::PlayMusic("audio/the_calm.mp3", 0.2f, true);
	}
}

bool Game::update(int deltaTime)
{
	currentScene->update(deltaTime);

	return bPlay;
}

void Game::render()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	currentScene->render();
}

void Game::keyPressed(int key)
{
	if (key == GLFW_KEY_ESCAPE) // Escape code
		bPlay = false;
	keys[key] = true;
}

void Game::resize(int width, int height)
{
	windowHeight = height;
	windowWidth = width;
	currentScene->resize(width, height);
}

void Game::keyReleased(int key)
{
	keys[key] = false;
}

void Game::mouseMove(int x, int y)
{
}

void Game::mousePress(int button)
{
}

void Game::mouseRelease(int button)
{
}

bool Game::getKey(int key) const
{
	return keys[key];
}

void Game::changeScene(Scene* scene, glm::ivec2 posPlayer)
{
	currentScene = scene;
	currentScene->init(player);
	player->setPosition(glm::vec2(float(posPlayer.x), float(posPlayer.y)));
	currentScene->resize(windowWidth, windowHeight);
}
void Game::changeScene(Scene* scene)
{
	currentScene = scene;
	currentScene->init(player);
	currentScene->resize(windowWidth, windowHeight);
}

void Game::buttonStart()
{
	changeScene(new SceneExt1(), glm::ivec2(250, 250));
}
void Game::buttonQuit()
{
	bPlay = false;
}

void Game::reset()
{
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	player = new Player();
	currentScene = new SceneMenuIni();
	currentScene->init(player);
}