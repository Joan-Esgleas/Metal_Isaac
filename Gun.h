#ifndef _GUN_INCLUDE
#define _GUN_INCLUDE

#include "Weapon.h"
#include "Bullet.h"
#include <vector>

class Gun: public Weapon
{
public:
	void init(ShaderProgram& shaderProgram) override;
	bool can_attack() override;
	void attack() override;
	void changeAnimation(int animationID) override;
	void hit(Character& enemy) override;
	void ildeAnimation() override;
	void update(int deltaTime) override;
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram) override;


protected:
	vector<Bullet*> bullets;
};
#endif

