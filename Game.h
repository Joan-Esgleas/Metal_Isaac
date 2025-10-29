#ifndef _GAME_INCLUDE
#define _GAME_INCLUDE


#include <GLFW/glfw3.h>
#include "SceneMenuIni.h"
#include "SceneMenuEnd.h"

#include "SceneExt1.h"
#include "SceneExt2.h"
#include "SceneExt3.h"
#include "SceneExt4.h"
#include "SceneExt5.h"
#include "SceneExt6.h"

#include "SceneInt01.h"
#include "SceneInt02.h"
#include "SceneInt03.h"
#include "SceneInt04.h"
#include "SceneInt05.h"
#include "SceneInt06.h"
#include "SceneInt07.h"
#include "SceneInt08.h"
#include "SceneInt09.h"
#include "SceneInt10.h"
#include "SceneInt11.h"
#include "SceneInt12.h"
#include "SceneInt13.h"
#include "SceneInt14.h"
#include "SceneInt15.h"
#include "SceneInt16.h"
#include "SceneInt17.h"
#include "SceneInt18.h"



#define SCREEN_WIDTH 512
#define SCREEN_HEIGHT 480


// Game is a singleton (a class with a single instance) that represents our whole application


class Game
{

private:
	Game() {}
	
public:
	static Game &instance()
	{
		static Game G;
	
		return G;
	}
	
	void init();
	bool update(int deltaTime);
	void render();
	
	// Input callback methods
	void keyPressed(int key);
	void keyReleased(int key);
	void mouseMove(int x, int y);
	void mousePress(int button);
	void mouseRelease(int button);
	void resize(int width, int height);
	void reset();

	void changeScene(Scene* scene, glm::ivec2 posPlayer);
	void changeScene(Scene* scene);
	int getPlayerHealth() { return player->GetHealth(); };
	string getPlayerItem() { return player->GetItem(); };


	void buttonStart();
	void buttonQuit();

	bool getKey(int key) const;

private:
	bool bPlay; // Continue to play game?
	bool keys[GLFW_KEY_LAST+1]; // Store key states so that 
							    // we can have access at any time
	Player* player;
	Scene* currentScene;
	int windowWidth, windowHeight;
};


#endif // _GAME_INCLUDE


