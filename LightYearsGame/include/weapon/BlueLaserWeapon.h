#pragma once

#include "weapon/Weapon.h"
#include "bullet/BulletPool.h"
#include "bullet/BlueLaserBullet.h"

namespace ly
{
	class BlueLaserWeapon: public Weapon
	{
	public:
		BlueLaserWeapon(Level* level, Actor* owner);
		void update(float deltaTime, sf::RenderWindow& window) override;
		void shoot() override;
		
	private:
		static BulletPool<BlueLaserBullet> createPool(Level* level);
		//const std::string mTexturePath;
		BulletPool<BlueLaserBullet> mPool;

	};
}