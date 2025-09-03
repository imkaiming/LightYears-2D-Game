#include "weapon/Weapon.h"
#include "weapon/Bullet.h"
#include "framework/Core.h"
#include "framework/Level.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	// ISHOOTABLE

	Weapon::Weapon(Actor* owner, float fireRate, float damage): //, int ammo):
		mOwner{owner}, mFireRate{fireRate}, mDamage{damage},
		mCanShoot{true}, mCoolDownClock{}, texturePath{AssetConfig::getInstance().getResource(AssetKey::Texture::BULLET)}
		// mAmmo{ammo}
	{
	}

	void Weapon::shoot()
	{

		//@TODO
		if(canShoot() && !isReady())
		{
			// shoot implementation
			mCoolDownClock.restart();
			weak<Bullet> newBullet = mOwner->getLevel()->spawnActor<Bullet>(texturePath, this, 1000.f, mDamage);
			newBullet.lock()->setActorLocation(mOwner->getActorLocation());
			newBullet.lock()->setActorRotation(mOwner->getActorRotation());
			
			
		}
	}

	bool Weapon::canShoot() const
	{
		return mCanShoot;
	}

	bool Weapon::isReady() const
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