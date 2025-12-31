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
		Weapon{level, AssetKey::Texture::GUN00, owner, 0.2f, 50.f, 100},
		mPool{createPool(level, owner)}
	{
	}

	//BlueLaserWeapon::~BlueLaserWeapon() {};

	BulletPool<BlueLaserBullet> BlueLaserWeapon::createPool(weak<Level> level, weak<Actor> owner)
	{

		return BulletPool<BlueLaserBullet>(level, owner, std::static_pointer_cast<Weapon>(getWeakFromThis().lock()), (size_t)50);
	}

	void BlueLaserWeapon::tick(float deltaTime)
	{
		mPool.tick(deltaTime);
	}

	void BlueLaserWeapon::render(sf::RenderWindow& window)
	{
		mPool.render(window);
		Actor::render(window);
	}

	// ISHOOTABLE

	void BlueLaserWeapon::shoot()
	{
		if(canShoot() && !isActive())
		{
			mCoolDownClock.restart();
			mPool.shoot(mOwner.lock()->getActorLocation(), mOwner.lock()->getActorRotation());
		}
	}
}
