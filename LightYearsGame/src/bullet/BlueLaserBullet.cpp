#include "bullet/BlueLaserBullet.h"
//#include "framework/Actor.h"

namespace ly
{
	BlueLaserBullet::BlueLaserBullet(weak<Level>  level, weak<Weapon> weapon, uint8_t teamId):
		Bullet{level, weapon, AssetKey::Texture::BLUELASER, teamId, 500.f}
	//BlueLaserBullet::BlueLaserBullet(weak<Level>  level, weak<BulletPool<BlueLaserBullet>> pool, uint8_t teamId):
		//Bullet{level, AssetKey::Texture::BLUELASER, teamId, 500.f}, mPool{pool}
	{
	}

	weak<BulletPool<BlueLaserBullet>> BlueLaserBullet::getBulletPool() const
	{
		return mPool;
	}

	void BlueLaserBullet::onActorBeginOverlap(Actor* actor)
	{
		Bullet::onActorBeginOverlap(actor);
	}
	void BlueLaserBullet::onActorEndOverlap(Actor* actor)
	{
		Bullet::onActorEndOverlap(actor);
	}
}
