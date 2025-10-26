#ifndef _SOLDIER_INCLUDE
#define _SOLDIER_INCLUDE


#include "Sprite.h"
#include "TileMap.h"
#include "Character.h"
#include "Bullet.h"

#define SOLDIER_CHANGE_DIRECTION_DELAY 200
#define SOLDIER_IDLE_TIME_DELAY 1000

enum Direction { LEFT, RIGHT, UP, DOWN, NONE};
enum State { ILDE, PATROL, ATTACK};

class Soldier : public Character
{

public:
	~Soldier() override;
	void init(ShaderProgram& shaderProgram) override;
	void update(int deltaTime) override;
	void changeState(State state) { currentState = state; };
	void setObjective(Character& objective);
	void render(glm::mat4 modelview, ShaderProgram& shaderProgram) override;
	void takeDamage(int damage) override;


private:
	bool check_colision_player_left();
	bool check_colision_player_right();
	bool check_colision_player_up();
	bool check_colision_player_down();
	bool check_colision_player();

	void attackPlayer(int deltaTime);
	void patrol(int deltaTime);
	void idle(int deltaTime);

	void move();
	void updateTimers(int delta_time);
	void moveTowardsPlayer();

	bool playerInFieldOfview();

	Character* player;
	int changeDirectionTimer;
	int changeIldeDirectionTimer;
	Direction lastDirection;
	Direction currentDirection;
	State currentState;

	Bullet bullet;

	int hurtTimer; 
	int hurtDuration;
};


#endif // _PLAYER_INCLUDE


