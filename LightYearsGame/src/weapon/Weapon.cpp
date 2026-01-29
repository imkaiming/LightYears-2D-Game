#include "weapon/Weapon.h"
//#include "factory/WeaponConfig.h"

namespace ly
{
	Weapon::Weapon(weak<Level> level, weak<Actor> owner, const char* textureKey, float fireRate, float damage, float bulletSpeed, int ammoMag):
		Actor{level, textureKey}, mOwner{owner}, mFireRate{fireRate}, mDamage{damage}, mAmmoMag{ammoMag}, mCanShoot{true}, mCoolDownClock{}//, mBulletSpeed{bulletSpeed}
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