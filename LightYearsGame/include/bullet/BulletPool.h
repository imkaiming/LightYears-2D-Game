#pragma once
#include "framework/Core.h"
#include "factory/BulletRuntime.h"

namespace ly
{
	class Weapon;
	class Level;

	template <typename BulletType>
	class BulletPool final
	{
	public:
		//BulletPool(weak<Level> level, BulletConfig config, size_t size);
		BulletPool(weak<Level> level, const char* textureKey, float speed, size_t size);

		// every tick the active bullets still move even if we dont shoot
		void tick(float deltaTime)
		{
			std::for_each(mBullets.begin(), mBullets.end(),
						  [deltaTime](const unique<BulletType>& bullet)
			{
				if(bullet.get()->isActive())
				{
					bullet.get()->tick(deltaTime);
				}
			});
		}

		void render(sf::RenderWindow& window)
		{
			std::for_each(mBullets.begin(), mBullets.end(),
						  [&window](const unique<BulletType>& bullet)
			{
				if(bullet.get()->isActive())
				{
					bullet.get()->render(window);
				}
			});
		}

		// weapon position is always local 
		void shoot(const sf::Vector2f& weaponPositions, sf::Angle weaponRotation, const BulletRuntime& runtime)
		{
			if(mIterator == mBullets.end()) // looping
				mIterator = mBullets.begin();
			
			BulletType& bullet = *mIterator->get();
			if(!bullet.isActive())// reinitialisation
			{
				bullet.configureRuntime(runtime);
				bullet.setActive(true);
				bullet.setEnablePhysic(true);
				bullet.setActorLocation(weaponPositions);
				bullet.setActorRotation(weaponRotation);

			}

			if(mBullets.size() > 1)
				++mIterator;
		}

	private:

		List<unique<BulletType>> mBullets;
		typename List<unique<BulletType>>::iterator mIterator;
		weak<Level> mLevel;
		//BulletConfig mConfig;
		//size_t mSize;
	};
}
#include "bullet/BulletPool.inl"

