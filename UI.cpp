#include "UI.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "AnimatedText.h"

using namespace std;

UI * UI::createUI(const string& levelFile, ShaderProgram& program)
{
	UI* ui = new UI(levelFile, program);
	return ui;
}

UI::UI(const string& levelFile, ShaderProgram& program)
{
	showUI = true;
	this->program = &program;
	loadUI(levelFile);
	prepareArrays();
}

UI::~UI()
{
	free();

	for(auto b : buttons)
		delete b;
	for(auto t : texts)
		delete t;
	buttons.clear();
	texts.clear();
	delete background;
}

void UI::render(glm::mat4 modelview, glm::mat4 projection) const
{
	if (!showUI) return;

	glEnable(GL_TEXTURE_2D);
	tilesheet.use();
	glBindVertexArray(vao);
	glEnableVertexAttribArray(posLocation);
	glEnableVertexAttribArray(texCoordLocation);
	glDrawArrays(GL_TRIANGLES, 0, 6 * nTiles);
	glDisable(GL_TEXTURE_2D);

	for (auto b : buttons) {
		program->use();
		b->render(16, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), modelview, projection);
	}

	for (auto text : texts) {
		program->use();
		text->render(24, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), modelview, projection);
	}

}

void UI::free()
{
	glDeleteBuffers(1, &vbo);
}

void UI::update(int deltaTime)
{
	for (auto* t : texts) {
		t->update(deltaTime);
	}
}


bool UI::loadUI(const string& levelFile)
{
	ifstream fin;
	string line, UIsheetFile;
	stringstream sstream;
	string tileStr;

	fin.open(levelFile.c_str());
	if (!fin.is_open())
		return false;
	getline(fin, line);
	if (line.compare(0, 7, "UIMENU") != 0)
		return false;
	getline(fin, line);
	sstream.str(line);
	sstream >> UISize.x >> UISize.y;
	getline(fin, line);
	sstream.str(line);
	sstream >> tileSize >> blockSize;
	getline(fin, line);
	sstream.str(line);
	sstream >> UIsheetFile;
	tilesheet.loadFromFile(UIsheetFile, TEXTURE_PIXEL_FORMAT_RGBA);
	tilesheet.setWrapS(GL_CLAMP_TO_EDGE);
	tilesheet.setWrapT(GL_CLAMP_TO_EDGE);
	tilesheet.setMinFilter(GL_NEAREST);
	tilesheet.setMagFilter(GL_NEAREST);
	getline(fin, line);
	sstream.str(line);
	sstream >> tilesheetSize.x >> tilesheetSize.y;
	tileTexSize = glm::vec2(1.f / tilesheetSize.x, 1.f / tilesheetSize.y);

	texts.clear();

	for (int j = 0; j < UISize.y; j++) {
		getline(fin, line);
		stringstream lineStream(line);
		for (int i = 0; i < UISize.x; i++) {
			string element;
			lineStream >> element;
			
			if (element[0] == 'T' && element.length() > 1 && element[1] == '(') {
				size_t openParen = element.find('(');
				size_t closeParen = element.find(')', openParen);
				
				while (closeParen == string::npos && lineStream) {
					string nextPart;
					lineStream >> nextPart;
					element += " " + nextPart;
					closeParen = element.find(')', openParen);
				}
				
				if (closeParen != string::npos) {
					string textContent = element.substr(openParen + 1, closeParen - openParen - 1);
					Text* text = new Text();
					if (text->init(textContent)) {
						text->setPosition(glm::vec2(i * tileSize, j * tileSize));
						texts.push_back(text);
					}
					else {
						delete text;
					}
				}
			} else if (element[0] == 'A' && element.length() > 1 && element[1] == '(') {
				size_t openParen = element.find('(');
				size_t closeParen = element.find(')', openParen);
				
				while (closeParen == string::npos && lineStream) {
					string nextPart;
					lineStream >> nextPart;
					element += " " + nextPart;
					closeParen = element.find(')', openParen);
				}
				
				if (closeParen != string::npos) {
					string textContent = element.substr(openParen + 1, closeParen - openParen - 1);
					AnimatedText* atext = new AnimatedText();
					atext->init(textContent);
					atext->setPosition(glm::vec2(i * tileSize, j * tileSize));
					atext->setSpeed(10.0f);
					atext->start();
					texts.push_back(atext);
				}
			} else if (element[0] == 'B') {
				size_t openParen = element.find('(');
				size_t closeParen = element.find(')', openParen);
				while (closeParen == string::npos && lineStream) {
					string nextPart;
					lineStream >> nextPart;
					element += " " + nextPart;
					closeParen = element.find(')', openParen);
				}
				
				if (openParen != string::npos && closeParen != string::npos) {
					string iconNumberStr = element.substr(1, openParen - 1);
					string textContent = element.substr(openParen + 1, closeParen - openParen - 1);
					
					int iconNum = -1;
					try {
						iconNum = std::stoi(iconNumberStr);
					}
					catch (...) { }
					
					if (iconNum >= 0) {
						ButtonUI* button = new ButtonUI();
						button->init(textContent, UIsheetFile, glm::ivec2(i * tileSize, j * tileSize), *program,
							iconNum, 1, glm::vec2(blockSize, blockSize), glm::vec2(tileSize, tileSize));
						buttons.push_back(button);
					}
					else {
						ButtonUI* button = new ButtonUI();
						button->init(textContent, UIsheetFile, glm::ivec2(i * tileSize, j * tileSize), *program,
							0, 553, glm::vec2(0, 0), glm::vec2(tileSize*2, tileSize*2));
						buttons.push_back(button);
					}
				}
			}
		}
	}

	background = new int[UISize.x * UISize.y];
	for (int j = 0; j < UISize.y; j++)
	{
		for (int i = 0; i < UISize.x; i++) {
			fin >> tileStr;
			int tile = std::stoi(tileStr);
			background[j * UISize.x + i] = tile;
		}
	}
	fin.close();

	return true;
}

void UI::prepareArrays()
{
	int tile;
	glm::vec2 posTile, texCoordTile[2], halfTexel;
	vector<float> vertices;

	nTiles = 0;
	halfTexel = glm::vec2(0.5f / tilesheet.width(), 0.5f / tilesheet.height());
	for (int j = 0; j < UISize.y; j++)
	{
		for (int i = 0; i < UISize.x; i++)
		{
			tile = background[j * UISize.x + i];
			if (tile != 0)
			{
				// Non-empty tile
				nTiles++;
				posTile = glm::vec2(i * tileSize, j * tileSize);
				texCoordTile[0] = glm::vec2(float((tile - 1) % tilesheetSize.x) / tilesheetSize.x, float((tile - 1) / tilesheetSize.x) / tilesheetSize.y);
				texCoordTile[1] = texCoordTile[0] + tileTexSize;
				//texCoordTile[0] += halfTexel;
				texCoordTile[1] -= halfTexel;
				// First triangle
				vertices.push_back(posTile.x); vertices.push_back(posTile.y);
				vertices.push_back(texCoordTile[0].x); vertices.push_back(texCoordTile[0].y);
				vertices.push_back(posTile.x + blockSize); vertices.push_back(posTile.y);
				vertices.push_back(texCoordTile[1].x); vertices.push_back(texCoordTile[0].y);
				vertices.push_back(posTile.x + blockSize); vertices.push_back(posTile.y + blockSize);
				vertices.push_back(texCoordTile[1].x); vertices.push_back(texCoordTile[1].y);
				// Second triangle
				vertices.push_back(posTile.x); vertices.push_back(posTile.y);
				vertices.push_back(texCoordTile[0].x); vertices.push_back(texCoordTile[0].y);
				vertices.push_back(posTile.x + blockSize); vertices.push_back(posTile.y + blockSize);
				vertices.push_back(texCoordTile[1].x); vertices.push_back(texCoordTile[1].y);
				vertices.push_back(posTile.x); vertices.push_back(posTile.y + blockSize);
				vertices.push_back(texCoordTile[0].x); vertices.push_back(texCoordTile[1].y);
			}
		}
	}

	if (nTiles > 0) {
		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, 24 * nTiles * sizeof(float), &vertices[0], GL_STATIC_DRAW);
	}
	posLocation = program->bindVertexAttribute("position", 2, 4 * sizeof(float), 0);
	texCoordLocation = program->bindVertexAttribute("texCoord", 2, 4 * sizeof(float), (void*)(2 * sizeof(float)));
}