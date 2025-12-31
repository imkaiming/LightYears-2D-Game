#pragma once

#include "weapon/Weapon.h"
#include "bullet/BulletPool.h"
#include "bullet/BlueLaserBullet.h"


namespace ly
{
	class BlueLaserWeapon: public Weapon
	{
	public:
		BlueLaserWeapon(weak<Level> level, weak<Actor> owner);
		~BlueLaserWeapon() override = default;

		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		void shoot() override;
		//weak<Actor> getOwner() const { return Weapon::getOwner(); };

	private:

		BulletPool<BlueLaserBullet> createPool(weak<Level> level, weak<Actor> owner);

		//const std::string mTexturePath;
		//shared<sf::Texture> defaultTexture;

		BulletPool<BlueLaserBullet> mPool;

		//const char* defaultTextureKey = AssetKey::Texture::GUN00;

		//const char* getDefaultTextureKey() const override
		//{
		//	return AssetKey::Texture::GUN00;
		//}
	};
}