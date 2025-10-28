#include <iostream>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "Scene.h"
#include "Game.h"


Scene::Scene()
{
}
Scene::~Scene() {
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





