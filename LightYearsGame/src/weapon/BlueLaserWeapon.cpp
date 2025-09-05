#include "weapon/BlueLaserWeapon.h"
#include "framework/Core.h"
//#include "framework/Level.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	BlueLaserWeapon::BlueLaserWeapon(Level* level, Actor* owner):
		//mTexturePath{},
		Weapon{level, owner, 0.1f, 50.f, 100},
		mPool{createPool(level)}
	{
		//shared<sf::Texture> texture = std::make_shared<sf::Texture>(mTexturePath);
		//BlueLaserBullet b(level, std::move(texture));

	}

	BulletPool<BlueLaserBullet> BlueLaserWeapon::createPool(Level* level)
	{
		const std::string texturePath = AssetConfig::getInstance().getResource(AssetKey::Texture::BLUELASER);
		//LOG("bullet sprite load with : %s", texturePath.c_str());
		shared<sf::Texture> texture = AssetCache::getInstance().loadTexture(texturePath);
		return BulletPool<BlueLaserBullet>(level, texture, (size_t)1);
	}

	void BlueLaserWeapon::update(float deltaTime, sf::RenderWindow& window)
	{
		mPool.update(deltaTime, window);
	}

	// ISHOOTABLE

	void BlueLaserWeapon::shoot()
	{
		if(canShoot() && !isActive())
		{
			mCoolDownClock.restart();
			mPool.shoot(mOwner->getActorLocation(), mOwner->getActorRotation());
		}
	}
}
