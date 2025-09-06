#include "weapon/BlueLaserWeapon.h"
#include "framework/Core.h"
//#include "framework/Level.h"
#include "framework/AssetKey.h"

#include <SFML/System/Time.hpp>

namespace ly
{
	BlueLaserWeapon::BlueLaserWeapon(Level* level, shared<sf::Texture> texture, Actor* owner):
		//mTexturePath{},
		Weapon{level, texture, owner, 0.2f, 50.f, 100},
		mPool{createPool(level)}
	{
		//shared<sf::Texture> texture = std::make_shared<sf::Texture>(mTexturePath);
		//BlueLaserBullet b(level, std::move(texture));

	}

	//BlueLaserWeapon::~BlueLaserWeapon() {};

	BulletPool<BlueLaserBullet> BlueLaserWeapon::createPool(Level* level)
	{
		const std::string texturePath = AssetConfig::getInstance().getResource(AssetKey::Texture::BLUELASER);
		shared<sf::Texture> texture = AssetCache::getInstance().loadTexture(texturePath);
		return BulletPool<BlueLaserBullet>(level, texture, (size_t)50);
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
			mPool.shoot(mOwner->getActorLocation(), mOwner->getActorRotation());
		}
	}
}
