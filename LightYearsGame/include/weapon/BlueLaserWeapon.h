#pragma once

#include "weapon/Weapon.h"
#include "bullet/BulletPool.h"
#include "bullet/BlueLaserBullet.h"


namespace ly
{
	class BlueLaserWeapon final: public Weapon
	{
	public:
		BlueLaserWeapon(weak<Level> level, weak<Actor> owner);
		~BlueLaserWeapon() override = default;

		//void beginPlay() override;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		void shoot() override;
		//void setPool(BulletPool<BlueLaserBullet> newPool);
		size_t getPoolSize() const;
		void beginPlay() override;
		//weak<Actor> getOwner() const { return Weapon::getOwner(); };

	private:

		size_t mPoolSize;
		//BulletPool<BlueLaserBullet> createPool(weak<Level> level, weak<Actor> owner);

		//const std::string mTexturePath;
		//shared<sf::Texture> defaultTexture;

		unique<BulletPool<BlueLaserBullet>> mPool;

	};
}