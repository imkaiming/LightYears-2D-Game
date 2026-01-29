#include "weapon/BlueLaserWeapon.h"
#include "bullet/BulletPool.h"
#include "factory/WeaponConfig.h"

namespace ly
{

	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner, const BlueLaserWeaponConfig& config):
		Weapon{level, owner, config.textureKey, config.fireRate, config.damage, config.bulletConfig.speed, config.ammoMag}, mPoolSize{config.poolSize}, mPool{nullptr}, mConfig{config}
	{
	}

	void BlueLaserWeapon::initialisation()
	{
		if(mPool) return;   // init une seule fois

		// bullet pool creation
		if(shared<Weapon> sharedWeapon = std::static_pointer_cast<Weapon>(getWeakFromThis().lock()))
			mPool = std::make_unique<BulletPool<BlueLaserBullet>>(getLevel(), 
																  mConfig.bulletConfig.textureKey, 
																  mConfig.bulletConfig.speed, 
																  mPoolSize);
		else throw std::runtime_error("BlueLaserWeapon initialisation weak expired!");
	}


	const BulletRuntime BlueLaserWeapon::makeBulletRuntime() const
	{
		return BulletRuntime{
		.teamId = getTeamId(),
		.damage = mDamage
		};
	}

	void BlueLaserWeapon::tick(float deltaTime)
	{
		if(mPool)
			mPool->tick(deltaTime);
	}

	void BlueLaserWeapon::render(sf::RenderWindow& window)
	{
		if(mPool)
			mPool->render(window);
		Weapon::render(window);
	}

	// ISHOOTABLE

	void BlueLaserWeapon::shoot()
	{
		if(!mPool)initialisation();
		if(!canShoot() || isActive()) return;

		mCoolDownClock.restart();
		//const BulletRuntime rt = ;
		mPool->shoot(getActorLocation(), getActorRotation(), makeBulletRuntime());
	}
}
