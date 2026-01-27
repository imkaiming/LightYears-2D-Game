#include "weapon/BlueLaserWeapon.h"
#include "bullet/BulletPool.h"
#include "factory/WeaponSpec.h"

namespace ly
{

	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner, const BlueLaserWeaponSpec& spec) :
		Weapon{level, owner, spec.weaponTextureKey, spec.fireRate, spec.damage, spec.ammoMag}, mPoolSize{spec.poolSize}, mPool{nullptr}
	{
	}

	//BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner, size_t poolSize):
	//	Weapon{level, owner, AssetKey::Texture::GUN00, 0.2f, 20.f, 100},
	//	mPoolSize{poolSize},
	//	mPool{nullptr}
	//{
	//}

	//BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner, size_t poolSize, float fireRate, float mDamage, int ammoMag):
	//	Weapon{level, owner, AssetKey::Texture::GUN00, fireRate, mDamage, ammoMag},
	//	mPoolSize{poolSize},
	//	mPool{nullptr}
	//{
	//}

	void BlueLaserWeapon::initialisation()
	{
		if(mPool) return;   // init une seule fois

		// bullet pool creation
		if(shared<Weapon> sharedWeapon = std::static_pointer_cast<Weapon>(getWeakFromThis().lock()))
			mPool = std::make_unique<BulletPool<BlueLaserBullet>>(getLevel(), sharedWeapon, mPoolSize);
		else throw std::runtime_error("BlueLaserWeapon initialisation weak expired!");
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
		mPool->shoot(getActorLocation(), getActorRotation());
	}


}
