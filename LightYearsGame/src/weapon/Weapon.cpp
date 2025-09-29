#include "weapon/Weapon.h"
#include "framework/AssetConfig.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	Weapon::Weapon(weak<Level> level, shared<sf::Texture> texture, weak<Actor> owner, float fireRate, float damage, int ammoMag):
		Actor{level, texture}, mOwner{owner}, mFireRate{fireRate}, mDamage{damage}, mAmmoMag{ammoMag},
		mCanShoot{true}, mCoolDownClock{}//, mLevel{level}
	{
	}

	// ISHOOTABLE

	bool Weapon::canShoot() const
	{
		return mCanShoot;
	}

	bool Weapon::isActive() const
	{
		//LOG("firerate %.2f", mFireRate);
		//LOG("clock %.2f", mCoolDownClock.getElapsedTime().asSeconds());

		if(mCoolDownClock.getElapsedTime().asSeconds() > mFireRate)
			return false;
		return true;
	}

	sf::Clock Weapon::getClock() const
	{
		return mCoolDownClock;
	}

	void Weapon::setFireRate(float fireRate)
	{
		mFireRate = fireRate;
	}

	float Weapon::getFireRate() const
	{
		return mFireRate;
	}

	float Weapon::getDamage() const
	{
		return mDamage;
	}
}