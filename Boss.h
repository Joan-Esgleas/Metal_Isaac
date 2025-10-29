#ifndef _BOSS_INCLUDE
#define _BOSS_INCLUDE

#include "Sprite.h"
#include "TileMap.h"
#include "Character.h"
#include "PickUp.h"
#include <list>

class Boss : public Character
{
public:
 ~Boss() override;
 void init(ShaderProgram& shaderProgram) override;
 void update(int deltaTime) override;
 void render(glm::mat4 modelview, ShaderProgram& shaderProgram) override;


 void setObjective(Character& objective);
 void takeDamage(int damage) override;

private:
 enum class Direction { LEFT, RIGHT, UP, DOWN, NONE };
 enum class State { IDLE, PATROL, ATTACK };

 bool checkCollisionWithPlayer();
 void attackPlayer(int deltaTime);
 void patrol(int deltaTime);
 void idle(int deltaTime);
 void changeState(Boss::State state) { currentState = state; };

 void move();
 void updateTimers(int delta_time);
 void moveTowardsPlayer();

 bool playerInFieldOfview();

private:
 Player* player = nullptr;
 int changeDirectionTimer =0;
 int changeIdleDirectionTimer =0;
 Direction lastDirection = Direction::NONE;
 Direction currentDirection = Direction::NONE;
 Boss::State currentState = State::PATROL;
 ShaderProgram* shaderProg;
 
 list<PickUp*> boms;

 int hurtTimer =0;
 int hurtDuration =500;

 int attackCooldown =2000;
 int attackTimer =0;
};

#endif
