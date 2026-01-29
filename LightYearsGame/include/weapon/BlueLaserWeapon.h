#pragma once

#include "weapon/Weapon.h"
#include "bullet/BlueLaserBullet.h"
#include "factory/BulletRuntime.h"
#include "factory/WeaponConfig.h"

namespace ly
{
	//struct BlueLaserWeaponConfig;
	class BlueLaserWeapon final: public Weapon
	{
	public:
		BlueLaserWeapon(weak<Level> level, weak<Actor> owner, const BlueLaserWeaponConfig& config);
		~BlueLaserWeapon() override = default;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		void shoot() override;
		void initialisation() override;
		size_t getPoolSize() const { return mPoolSize; };

	protected:
		const BulletRuntime makeBulletRuntime() const;
	private:
		size_t mPoolSize;
		unique<BulletPool<BlueLaserBullet>> mPool;
		BlueLaserWeaponConfig mConfig;
		BulletRuntime mBulletRuntime;
	};
}