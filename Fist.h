#ifndef _FIST_INCLUDE
#define _FIST_INCLUDE

#include "Weapon.h"

class Fist : public Weapon
{
public:
	void init(ShaderProgram& shaderProgram) override;
	void setCollision(glm::vec2 col) { collision_size = col; };
	bool can_attack() override;
	void attack() override;
	void changeAnimation(int animationID) override;
	void hit(Character& enemy) override;
	void ildeAnimation() override;
	void update(int deltaTime) override;

protected:
	bool check_colision_target_left(Character& target);
	bool check_colision_target_right(Character& target);
	bool check_colision_target_up(Character& target);
	bool check_colision_target_down(Character& target);

	glm::vec2 collision_size;
};
#endif

