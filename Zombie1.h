#include "Entity.h"


class Zombie1 : public Entity {
private:
	float mDamageMultiplierN;
	float mDamageMultI;

public: 
	Zombie1(int health = 1, float speed = 60.f, double damage = 1, int numOfXP = 5)
		: Entity(health, speed, damage, numOfXP), mDamageMultiplierN(1.5), mDamageMultI(1.2) {
	}


	double damageDone(char gameType, int round) const override { //increase in damage per the current round

			double currDamage = mDamage;
			//maybe round gets set to -1 when overint
			if (gameType == 'N') { // normal/ 3 wave mode
				if (round >= 3) {
					currDamage = mDamage * std::pow(mDamageMultiplierN, round - 1); // 1.5x per round- still deals just base damage 0 indx!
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
