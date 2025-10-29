#ifndef _TEXT_INCLUDE
#define _TEXT_INCLUDE


#include <ft2build.h>
#include FT_FREETYPE_H
#include "Texture.h"
#include "ShaderProgram.h"
#include "TexturedQuad.h"


#define NUM_CHARACTERS (128 - 32)
#define FONT_FILENAME "fonts/ARCADECLASSIC.TTF"


struct CharMetrics
{
	int tx, ty; 		// Pos x, y inside texture in pixels
	int sx, sy; 		// Size of char in pixels
	int ax, ay; 		// Advance for each character in a string sequence
	int bl, bt; 		// Bitmap left and top adjusting
};


// Using Freetype the Text class is capable of building a texture atlas
// for a given font and size. Combining with TexturedQuad allows it 
// to render text strings


class Text
{

public:
	Text();
	virtual ~Text();

	bool init(const string& text_content);
	void destroy();

	ShaderProgram& getProgram();
	int getSize() const;
	virtual void update(int deltaTime) {}
	virtual void render(char c, const glm::vec2& pixel, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	virtual void render(const glm::vec2& pixel, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	virtual void render(int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	void setText(const string& str);
	void setPosition(const glm::vec2& pos);
	glm::vec2 getPosition() const;

protected:
	void renderPrefix(size_t count, const glm::vec2& pixel, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	void renderPrefix(size_t count, int size, const glm::vec4& color, glm::mat4 modelview, glm::mat4 projection);
	const string& getText() const { return text_content; }

private:
	void initShaders();
	bool extractCharSizes(int* maxCharWidth, int* maxCharHeight);
	void createTextureAtlas();

private:
	int fontSize, textureSize, maxCharWidth, maxCharHeight;
	FT_Face face;
	CharMetrics chars[NUM_CHARACTERS];
	Texture textureAtlas;
	ShaderProgram program;
	TexturedQuad* quad;
	glm::vec2 posText;
	glm::ivec2 tileMapDispl;

	static bool bLibInit;
	static FT_Library library;
	string text_content;
	bool esVida = false;
	bool esObjeto = false;
};


#endif // _TEXT_INCLUDE