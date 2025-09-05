#include "weapon/Weapon.h"
#include "framework/AssetConfig.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	Weapon::Weapon(Level* level, Actor* owner, float fireRate, float damage, int ammoMag):
		mOwner{owner}, mFireRate{fireRate}, mDamage{damage}, mAmmoMag{ammoMag},
		mCanShoot{true}, mCoolDownClock{}, mLevel{level}
	{
	}

	// ISHOOTABLE

	bool Weapon::canShoot() const
	{
		return mCanShoot;
	}

	bool Weapon::isActive() const
	{
		if(mCoolDownClock.getElapsedTime().asSeconds() > mFireRate)
			return false;
		return true;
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