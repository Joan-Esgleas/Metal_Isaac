#ifndef _SCENEMENUEND_INCLUDE
#define _SCENEMENUEND_INCLUDE

#include "Scene.h"

class SceneMenuEnd : public Scene
{
public:
	SceneMenuEnd();
	~SceneMenuEnd() override;
	void init(Player* player) override;
	void update(int deltaTime) override;
	void render() override;

protected:
	UI* ui;
};
#endif

