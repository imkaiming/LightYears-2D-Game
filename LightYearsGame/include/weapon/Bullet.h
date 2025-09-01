#pragma once

#include "framework/Actor.h"

namespace ly
{
	class Weapon;
	class Bullet: public Actor
	{
	public:
		Bullet(Level* level, shared<sf::Texture> texture, Weapon* weapon, float speed, float damage);
		void tick(float deltaTime) override;
		//void setSpeed(float speed);
		float getDamage() const;
		void onHit();

	private:
		void move(float deltaTime);
		Weapon* mWeapon;
		float mSpeed, mDamage;
	};
}