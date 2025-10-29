#ifndef _TILE_MAP_INCLUDE
#define _TILE_MAP_INCLUDE


#include <glm/glm.hpp>
#include <vector>
#include "Texture.h"
#include "ShaderProgram.h"


// Class Tilemap is capable of loading a tile map from a text file in a very
// simple format (see level01.txt for an example). With this information
// it builds a single VBO that contains all tiles. As a result the render
// method draws the whole map independently of what is visible.


class TileMap
{

private:
	TileMap(const string& levelFile, ShaderProgram& program);

public:
	// Tile maps can only be created inside an OpenGL context
	static TileMap* createTileMap(const string& levelFile, ShaderProgram& program);

	~TileMap();

	void render() const;
	void free();

	int getTileSize() const { return tileSize; }

	bool collisionMoveLeft(const glm::ivec2& pos, const glm::ivec2& size) const;
	bool collisionMoveRight(const glm::ivec2& pos, const glm::ivec2& size) const;
	bool collisionMoveUp(const glm::ivec2& pos, const glm::ivec2& size) const;
	bool collisionMoveDown(const glm::ivec2& pos, const glm::ivec2& size) const;
	std::vector<glm::ivec2> getEnemyPositions() const { return enemyPositions; }
	std::vector<std::pair<std::string, std::pair<int, int>>> getExitPositions() const {return exitTriggers;}
	std::vector<glm::ivec2> getDogPositions() const { return dogPositions; }


private:
	bool loadLevel(const string& levelFile);
	void prepareArrays(ShaderProgram& program);

private:
	GLuint vao;
	GLuint vbo;
	GLint posLocation, texCoordLocation;
	int nTiles;
	glm::ivec2 mapSize, tilesheetSize;
	int tileSize, blockSize;
	Texture tilesheet;
	glm::vec2 tileTexSize;
	int* foreground;
	int* background;
	std::vector<glm::ivec2> enemyPositions;
	std::vector<std::pair<std::string, std::pair<int, int>>> exitTriggers;
	std::vector<glm::ivec2> dogPositions;

};


#endif // _TILE_MAP_INCLUDE



