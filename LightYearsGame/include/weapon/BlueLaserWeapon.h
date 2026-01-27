#pragma once

#include "weapon/Weapon.h"
#include "bullet/BlueLaserBullet.h"

namespace ly
{
	class BlueLaserWeaponSpec;
	class BlueLaserWeapon final: public Weapon
	{
	public:
		BlueLaserWeapon(weak<Level> level, weak<Actor> owner, const BlueLaserWeaponSpec& spec);
		~BlueLaserWeapon() override = default;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		void shoot() override;
		void initialisation() override;

		size_t getPoolSize() const { return mPoolSize; };

	private:
		size_t mPoolSize;
		unique<BulletPool<BlueLaserBullet>> mPool;
	};
}