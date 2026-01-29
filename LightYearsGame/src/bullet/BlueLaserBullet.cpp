#include "bullet/BlueLaserBullet.h"

namespace ly
{
	BlueLaserBullet::BlueLaserBullet(weak<Level>  level,const char* textureKey, float speed):
		Bullet{level, textureKey, speed}
	{
	}

	BlueLaserBullet::BlueLaserBullet(weak<Level>  level,const char* textureKey, float speed, uint8_t teamId, float damage):
		Bullet{level, textureKey, speed, teamId, damage}
	{
	}

	weak<BulletPool<BlueLaserBullet>> BlueLaserBullet::getBulletPool() const
	{
		return mPool;
	}

}
