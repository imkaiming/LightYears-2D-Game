#include "weapon/BlueLaserWeapon.h"
#include "framework/Core.h"
//#include "framework/Level.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, shared<sf::Texture> texture, weak<Actor> owner):
		Weapon{level, texture, owner, 0.2f, 50.f, 100},
		mPool{createPool(level, owner)}
	{
		//shared<sf::Texture> texture = std::make_shared<sf::Texture>(mTexturePath);
		//BlueLaserBullet b(level, std::move(texture));

	}

	//BlueLaserWeapon::~BlueLaserWeapon() {};

	BulletPool<BlueLaserBullet> BlueLaserWeapon::createPool(weak<Level> level, weak<Actor> owner)
	{
		const std::string texturePath = AssetConfig::getInstance().getResource(AssetKey::Texture::BLUELASER);
		shared<sf::Texture> texture = AssetCache::getInstance().loadTexture(texturePath);
		return BulletPool<BlueLaserBullet>(level, owner, std::static_pointer_cast<Weapon>(getWeakFromThis().lock()), texture, (size_t)50);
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
