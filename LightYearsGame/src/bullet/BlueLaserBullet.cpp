#include "bullet/BlueLaserBullet.h"
//#include "framework/Actor.h"

namespace ly
{
	BlueLaserBullet::BlueLaserBullet(weak<Level>  level, uint8_t teamId, float damage):
		Bullet{level, AssetKey::Texture::BLUELASER, teamId, 1500.f, damage}
	{
	}

	weak<BulletPool<BlueLaserBullet>> BlueLaserBullet::getBulletPool() const
	{
		return mPool;
	}

	//void BlueLaserBullet::onActorBeginOverlap(Actor* actor)
	//{
	//	Bullet::onActorBeginOverlap(actor);
	//}
	//void BlueLaserBullet::onActorEndOverlap(Actor* actor)
	//{
	//	Bullet::onActorEndOverlap(actor);
	//}
}
