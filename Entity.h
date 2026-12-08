#pragma once
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
using std::vector;

//should class Entity be Abstract
class Entity {
protected:
	int mCurrHealth;
	int mSpeed;
	double mDamage;
	int mNumOfXP;
	bool mBaseHitBoxBreached;
	sf::Vector2f mPos;
	float mCoolDown; // cool down on attack against base

public:
	Entity(int health, int speed, double damage, int numOfXP) : mCurrHealth(health), mSpeed(speed), mDamage(damage), mNumOfXP(numOfXP), mBaseHitBoxBreached(false), mCoolDown(0.f) {

	}
	virtual ~Entity() = default;

	/*void setSpeedOfEntity(int speed) { 
		mSpeed = speed;
	}*/


	int Health(char defenseType, int& damageTaken, bool hitBox); // limits to health added if possible regen?

	void damageTaken(bool hitBox, double damage) { 
		if (hitBox) {
			mCurrHealth = mCurrHealth - damage;
			if (mCurrHealth < 0) {
				mCurrHealth = 0;
			}
		}
	}
	virtual double damageDone(char gameType, int round) const = 0 ; //increase in damage per the current round - return the damage amount

	//update function to update where enemy is on game tiles- updates once per frame??? used in game loop
	void update(float dt, const vector<sf::Vector2f>& path) { // time passed since last frame, 
		if (!mBaseHitBoxBreached) {
			//keep moving toward way point
		}
		else {
			//stop and start dealing damage on base
			mCoolDown += dt;
		}
	}
	
	//virtual int amountOfXP(int round) = 0; //calculates based on both the round/wave and type/level of enemy
	//void appearance();

	bool isAlive() const {
		return mCurrHealth > 0;
	}


};
