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
	float mSpeed = 120.f;
	double mDamage;
	int mNumOfXP;
	bool mBaseHitBoxBreached;
	float mCoolDown; // cool down on attack against base
	const float mAttack = 1.f;
	bool mReadyToHit = false;

	sf::Texture zombieTexture;
	sf::Sprite sprite;
	float mHitFlash = 0.f;
	std::vector<sf::Vector2f> mWaypoints;
	std::size_t mCurrentWaypoint = 1; // bc 'S' is at 0
	bool mBlockedByWall = false;



public:
	Entity(int health, int speed, double damage, int numOfXP)
		: mCurrHealth(health),
		mSpeed(speed),
		mDamage(damage),
		mNumOfXP(numOfXP),
		mBaseHitBoxBreached(false),
		mCoolDown(0.f),
		sprite(zombieTexture)
	{
		zombieTexture.loadFromFile("Zombie1.png");
		sprite.setTexture(zombieTexture, true);
		sprite.setScale({ 2.f,2.f });

		//sprite.setFillColor(sf::Color::Red);
		//sprite.setRadius(14.f);
		sprite.setOrigin({ 30.f, 50.f });


		if (!mWaypoints.empty()) {
			sprite.setPosition(mWaypoints[0]);
		}

	}
	virtual ~Entity() = default;

	void setSpeedOfEntity(int speed) {
		mSpeed = speed;
	}

	void setHealth(int health) {
		mCurrHealth = health;
	}
	void setBlocked(bool b) {
		mBlockedByWall = b;
	}

	bool getAttackReady() {
		bool h = mReadyToHit;
		mReadyToHit = false; // 1 cooldown = 1 hit
		return h;
	}

	bool hasNextWaypoint() const {
		return mCurrentWaypoint < mWaypoints.size();
	}

	sf::Vector2f nextWaypoint() const {
		return mWaypoints[mCurrentWaypoint];
	}

	void damageTaken(bool hitBox, double damage) {
		if (hitBox) {
			mCurrHealth = mCurrHealth - damage;
			mHitFlash = 0.1f; // Flashes zombie red on impact
			if (mCurrHealth < 0) {
				mCurrHealth = 0;
			}
		}
	}
	virtual double damageDone(char gameType, int round) const = 0; //increase in damage per the current round - return the damage amount

	//update function to update where enemy is on game tiles- updates once per frame used in game loop
	virtual void update(float dt) { // time passed since last frame, 
		if (mHitFlash > 0.f) {
			mHitFlash -= dt;
			sprite.setColor(mHitFlash > 0.f ? sf::Color(255, 90, 90) : sf::Color::White);
		}
		if (mCurrentWaypoint >= mWaypoints.size()) {
			mBaseHitBoxBreached = true; // Reached 'B' - base

			return;
		}

		if (mBlockedByWall) {
			mCoolDown += dt;
			if (mCoolDown >= mAttack) { // calculate cool down against attack interval
				mCoolDown -= mAttack;
				mReadyToHit = true; //ready to do another attack
			}
			return; // returns before any movement code can run - freeze sprites
		}
		mCoolDown = 0.f;//reset

		//used Claude to help model my calculations for the waypoints that update every frame
		sf::Vector2f target = mWaypoints[mCurrentWaypoint];
		sf::Vector2f diff = target - sprite.getPosition(); // target waypoint - sprite's current x,y pos
		float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y); // find distance from zombie to targ- pythag theorem 


		if (distance <= mSpeed * dt) { // if enemy can reach way point
			sprite.setPosition(target); // dont overshoot corner- snap sprite to correct pos
			++mCurrentWaypoint; // aim at next target way point
		}
		else { // keep moving
			sf::Vector2f direction = diff / distance;
			sprite.move(direction * mSpeed * dt);
		}
	}

	void setWaypoints(const std::vector<sf::Vector2f>& wp) {
		mWaypoints = wp;
		mCurrentWaypoint = 1;
		if (!mWaypoints.empty())
			sprite.setPosition(mWaypoints[0]);
	}

	int xpValue() const {
		return mNumOfXP;
	}

	bool isAlive() const {
		return mCurrHealth > 0;
	}

	void draw(sf::RenderWindow& window) const {
		window.draw(sprite);
	}

	bool hasBreachedBase() const { return mBaseHitBoxBreached; }

	sf::Vector2f getPosition() const { return sprite.getPosition(); }
	int getHealth() const { return mCurrHealth; }
};
