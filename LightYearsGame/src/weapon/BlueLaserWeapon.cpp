#include "weapon/BlueLaserWeapon.h"
#include "framework/Core.h"
//#include "framework/Level.h"


#include <SFML/System/Time.hpp>

namespace ly
{

	//const std::string BlueLaserWeapon::defaultTextureKey = AssetKey::Texture::GUN00;
	//static const std::string loadDefaultTexture()
	//{
	//	return AssetLookUp::getInstance().getResource(AssetKey::Texture::GUN00);
	//}

	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner):
		Weapon{level, owner, AssetKey::Texture::GUN00, 0.2f, 20.f, 100},
		mPoolSize{50},
		mPool{nullptr}
	{
	}

	//void BlueLaserWeapon::beginPlay()
	//{
	//	Weapon::beginPlay();
	//}

	void BlueLaserWeapon::initialisation()
	{
		mPool = std::make_unique<BulletPool<BlueLaserBullet>>(getLevel(),
															  std::static_pointer_cast<Weapon>(getWeakFromThis().lock()), mPoolSize);
	}

	//BlueLaserWeapon::~BlueLaserWeapon() {};

	//BulletPool<BlueLaserBullet> BlueLaserWeapon::createPool(weak<Level> level, weak<Actor> owner)
	//{

	//	return BulletPool<BlueLaserBullet>(getLevel(), getOwner(), mPoolSize); //(size_t)50);
	//}

	void BlueLaserWeapon::tick(float deltaTime)
	{
		if(mPool)
			mPool->tick(deltaTime);
	}

	void BlueLaserWeapon::render(sf::RenderWindow& window)
	{
		if(mPool)
			mPool->render(window);
		Actor::render(window);
	}

	// ISHOOTABLE

	void BlueLaserWeapon::shoot()
	{
		if(canShoot() && !isActive() && mPool)
		{
			mCoolDownClock.restart();
			mPool->shoot(mOwner.lock()->getActorLocation(), mOwner.lock()->getActorRotation());

		}
	}
	//void BlueLaserWeapon::setPool(BulletPool<BlueLaserBullet> newPool)
	//{
	//	mPool = newPool;
	//}


	size_t BlueLaserWeapon::getPoolSize() const
	{
		return mPoolSize;
	}

}
