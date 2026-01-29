#pragma once

#include "bullet/Bullet.h"
#include "bullet/BulletPool.h"

namespace ly
{
	class BlueLaserBullet final: public Bullet
	{
	public:
		BlueLaserBullet(weak<Level>  level, const char* textureKey, float speed);
		BlueLaserBullet(weak<Level>  level, const char* textureKey, float speed, uint8_t teamId, float damage);

		weak<BulletPool<BlueLaserBullet>> getBulletPool() const;
	private:
		//float mSpriteSizeX;
		weak<BulletPool<BlueLaserBullet>> mPool;
	};
}