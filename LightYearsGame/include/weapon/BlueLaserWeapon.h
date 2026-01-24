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
		BlueLaserWeapon(weak<Level> level, weak<Actor> owner, size_t poolSize);
		~BlueLaserWeapon() override = default;
		//~BlueLaserWeapon() override;

		void beginPlay() override;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		void shoot() override;
		void initialisation() override;
		size_t getPoolSize() const;

	private:
		size_t mPoolSize;
		unique<BulletPool<BlueLaserBullet>> mPool;
	};
}