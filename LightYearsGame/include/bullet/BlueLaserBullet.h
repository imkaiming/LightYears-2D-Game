#pragma once

#include "bullet/Bullet.h"

namespace ly
{

	class BlueLaserBullet: public Bullet
	{
	public:
		BlueLaserBullet(weak<Level>  level, weak<Weapon> weapon, uint8_t teamId);
		//BlueLaserBullet(weak<Level>  level, weak<BulletPool<BlueLaserBullet>> pool, uint8_t teamId);

		void onActorBeginOverlap(Actor* actor) override;
		void onActorEndOverlap(Actor* actor) override;
		weak<BulletPool<BlueLaserBullet>> getBulletPool() const;
	private:

		//shared<sf::Texture> mTexture;

		//const char* defaultTextureKey = AssetKey::Texture::BLUELASER;

		//const char* getDefaultTextureKey() const override
		//{
		//	return AssetKey::Texture::BLUELASER;
		//}
		weak<BulletPool<BlueLaserBullet>> mPool;
	};
}