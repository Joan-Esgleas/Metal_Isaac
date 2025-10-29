#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "TileMap.h"


using namespace std;


TileMap *TileMap::createTileMap(const string &levelFile, ShaderProgram &program)
{
	TileMap *map = new TileMap(levelFile, program);
	
	return map;
}


TileMap::TileMap(const string &levelFile, ShaderProgram &program)
{
	loadLevel(levelFile);
	prepareArrays(program);
}

TileMap::~TileMap()
{
	enemyPositions.clear();
	if(foreground != NULL)
		delete foreground;
	if (background != NULL)
		delete background;
}


void TileMap::render() const
{
	glEnable(GL_TEXTURE_2D);
	tilesheet.use();
	glBindVertexArray(vao);
	glEnableVertexAttribArray(posLocation);
	glEnableVertexAttribArray(texCoordLocation);
	glDrawArrays(GL_TRIANGLES,0,6 * nTiles);
	glDisable(GL_TEXTURE_2D);
}

void TileMap::free()
{
	glDeleteBuffers(1, &vbo);
}

bool TileMap::loadLevel(const string& levelFile)
{
	ifstream fin;
	string line, tilesheetFile;
	stringstream sstream;
	string tileStr;

	fin.open(levelFile.c_str());
	if (!fin.is_open())
		return false;
	getline(fin, line);
	if (line.compare(0,7, "TILEMAP") !=0)
		return false;
	getline(fin, line);
	sstream.str(line);
	sstream >> mapSize.x >> mapSize.y;
	getline(fin, line);
	sstream.str(line);
	sstream >> tileSize >> blockSize;
	getline(fin, line);
	sstream.str(line);
	sstream >> tilesheetFile;
	tilesheet.loadFromFile(tilesheetFile, TEXTURE_PIXEL_FORMAT_RGBA);
	tilesheet.setWrapS(GL_CLAMP_TO_EDGE);
	tilesheet.setWrapT(GL_CLAMP_TO_EDGE);
	tilesheet.setMinFilter(GL_NEAREST);
	tilesheet.setMagFilter(GL_NEAREST);
	getline(fin, line);
	sstream.str(line);
	sstream >> tilesheetSize.x >> tilesheetSize.y;
	tileTexSize = glm::vec2(1.f / tilesheetSize.x,1.f / tilesheetSize.y);

	foreground = new int[mapSize.x * mapSize.y];
	enemyPositions.clear();
	dogPositions.clear();

	for (int j =0; j < mapSize.y; j++) {
		for (int i =0; i < mapSize.x; i++) {
			fin >> tileStr;
			if (tileStr == "S") {
				enemyPositions.push_back(glm::ivec2(i, j));
				foreground[j * mapSize.x + i] =0;
			}
			else if (tileStr == "D") {
				dogPositions.push_back(glm::ivec2(i, j));
				foreground[j * mapSize.x + i] =0;
			}
			else if (!tileStr.empty() && tileStr[0] == 'E') {
				std::string nextId;
				size_t l = tileStr.find('(');
				size_t r = tileStr.find(')');
				if (l != std::string::npos && r != std::string::npos && r > l +1) {
					nextId = tileStr.substr(l +1, r - l -1);
				}
				else {
					nextId = ""; 
				}

				exitTriggers.push_back({ nextId, { i, j } });
				foreground[j * mapSize.x + i] =0; 
			}
			else {
				int tile = std::stoi(tileStr);
				foreground[j * mapSize.x + i] = tile;
			}
		}
	}

	background = new int[mapSize.x * mapSize.y];
	for (int j =0; j < mapSize.y; j++)
	{
		for (int i =0; i < mapSize.x; i++) {
			fin >> tileStr;
			int tile = std::stoi(tileStr);
			background[j * mapSize.x + i] = tile;
		}
	}
	fin.close();

	return true;
}

void TileMap::prepareArrays(ShaderProgram& program)
{
	int tile;
	glm::vec2 posTile, texCoordTile[2], halfTexel;
	vector<float> vertices;

	nTiles =0;
	halfTexel = glm::vec2(0.5f / tilesheet.width(),0.5f / tilesheet.height());
	for (int j =0; j < mapSize.y; j++)
	{
		for (int i =0; i < mapSize.x; i++)
		{
			tile = foreground[j * mapSize.x + i];
			if (tile !=0)
			{
				// Non-empty tile
				nTiles++;
				posTile = glm::vec2(i * tileSize, j * tileSize);
				texCoordTile[0] = glm::vec2(float((tile -1) % tilesheetSize.x) / tilesheetSize.x, float((tile -1) / tilesheetSize.x) / tilesheetSize.y);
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
			else {
				tile = background[j * mapSize.x + i];
				if (tile !=0)
				{
					// Non-empty tile
					nTiles++;
					posTile = glm::vec2(i * tileSize, j * tileSize);
					texCoordTile[0] = glm::vec2(float((tile -1) % tilesheetSize.x) / tilesheetSize.x, float((tile -1) / tilesheetSize.x) / tilesheetSize.y);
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
	}

	if (nTiles >0) {
		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER,24 * nTiles * sizeof(float), &vertices[0], GL_STATIC_DRAW);
	}
	posLocation = program.bindVertexAttribute("position",2,4 * sizeof(float),0);
	texCoordLocation = program.bindVertexAttribute("texCoord",2,4 * sizeof(float), (void*)(2 * sizeof(float)));
}

// Collision tests for axis aligned bounding boxes.
// Method collisionMoveDown also corrects Y coordinate if the box is
// already intersecting a tile below.

bool TileMap::collisionMoveLeft(const glm::ivec2& pos, const glm::ivec2& size) const
{
	int x = (pos.x + size.x / 4) / tileSize;
	int y0 = (pos.y + size.y / 2) / tileSize;
	int y1 = (pos.y + size.y - 1) / tileSize;

	for (int y = y0; y <= y1; y++) {
		if (x <0 || x > mapSize.x +1 || y <0 || y > mapSize.y -6)
			return true; // fuera del mapa = colisi�n
		if (foreground[y * mapSize.x + x] !=0)
			return true;
	}
	return false;
}

bool TileMap::collisionMoveRight(const glm::ivec2& pos, const glm::ivec2& size) const
{
	int x = (pos.x + 3 * size.x / 4 - 1) / tileSize;
	int y0 = (pos.y + size.y / 2) / tileSize;
	int y1 = (pos.y + size.y - 1) / tileSize;

	for (int y = y0; y <= y1; y++) {
		if (x <0 || x > mapSize.x || y <0 || y > mapSize.y -6)
			return true;
		if (foreground[y * mapSize.x + x] !=0)
			return true;
	}
	return false;
}

bool TileMap::collisionMoveUp(const glm::ivec2& pos, const glm::ivec2& size) const
{
	int y = (pos.y + size.y / 2) / tileSize;
	int x0 = (pos.x + size.x/4) / tileSize;
	int x1 = (pos.x + 3 * size.x / 4 - 1) / tileSize;

	for (int x = x0; x <= x1; x++) {
		if (x <0 || x > mapSize.x || y <0 || y > mapSize.y -6)
			return true;
		if (foreground[y * mapSize.x + x] !=0)
			return true;
	}
	return false;
}

bool TileMap::collisionMoveDown(const glm::ivec2& pos, const glm::ivec2& size) const
{
	int y = (pos.y + size.y - 1) / tileSize;
	int x0 = (pos.x + size.x / 4) / tileSize;
	int x1 = (pos.x + 3 * size.x / 4 - 1) / tileSize;

	for (int x = x0; x <= x1; x++) {
		if (x <0 || x > mapSize.x || y <0 || y > mapSize.y -6)
			return true;
		if (foreground[y * mapSize.x + x] !=0)
			return true;
	}
	return false;
}
