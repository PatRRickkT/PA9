#pragma once
#include "Entity.h"


class Zombie2 : public Entity {
private:
	float mDamageMultiplier;
	float mDamageMultI;

public:
	Zombie2(int health = 6, int speed = 5, double damage = 1.5, int numOfXP = 10)
		: Entity(health, speed, damage, numOfXP), mDamageMultiplier(1.5), mDamageMultI(1.2) {
	}

	double damageDone(char gameType, int round) const override { //increase in damage per the current round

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
