#pragma once
#include "Entity.h"

class Zombie3 : public Entity {
private:
	float mDamageMultiplier;
	float mDamageMultI;

public:
	Zombie3(int health = 20, int speed = 2, double damage = 3, int numOfXP = 15)
		: Entity(health, speed, damage, numOfXP), mDamageMultiplier(1.5), mDamageMultI(1.2){
	}

	double damageDone(char gameType, int round)  const override { //increase in damage per the current round

		int currDamage = 0;
		//maybe round gets set to -1 when over
		if (gameType == 'N') { // normal/ 3 wave mode
			if (round >= 3) {
				currDamage = mDamage * std::pow(mDamageMultiplier, round - 1); // 1.5x per round- still deals just base damage!
			}
		}
		else if (gameType == 'I') { // infinite
			if (round > 0) {
				currDamage = mDamage * std::pow(mDamageMultI, round - 1); // 1.2x per round
			}
		}
		return currDamage;
	}

};
