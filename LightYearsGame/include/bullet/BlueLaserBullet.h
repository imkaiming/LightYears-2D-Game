#pragma once

#include "bullet/Bullet.h"

namespace ly
{
	class BlueLaserBullet final: public Bullet
	{
	public:
		//BlueLaserBullet(weak<Level>  level, weak<Weapon> weapon, uint8_t teamId);
		BlueLaserBullet(weak<Level>  level, uint8_t teamId, float damage);
		//BlueLaserBullet(weak<Level>  level, BulletSpec spec, uint8_t teamId);

		//void onActorBeginOverlap(Actor* actor) override;
		//void onActorEndOverlap(Actor* actor) override;
		weak<BulletPool<BlueLaserBullet>> getBulletPool() const;
	private:
		//float mSpriteSizeX;
		weak<BulletPool<BlueLaserBullet>> mPool;
	};
}