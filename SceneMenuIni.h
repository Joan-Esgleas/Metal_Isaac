#ifndef _SCENEMENUINI_INCLUDE
#define _SCENEMENUINI_INCLUDE

#include "Scene.h"

class SceneMenuIni : public Scene
{
public:
	SceneMenuIni();
	~SceneMenuIni() override;
	void init(Player* player) override;
	void update(int deltaTime) override;
	void render() override;

protected:
	UI* ui;
	int selectedButton;
};
#endif

