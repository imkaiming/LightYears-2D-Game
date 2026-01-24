#pragma once

#include "framework/Core.h"
#include "bullet/Bullet.h"
#include "weapon/Weapon.h"

#include <SFML/Graphics/Texture.hpp>

namespace ly
{

	class Level;
	template <typename BulletType>
	class BulletPool
	{
	public:
		BulletPool() = delete;
		BulletPool(weak<Level> level, weak<Weapon> weapon, size_t lenght);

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

		// when the iterator meet the end of the vector we need to loop back to 
		// the begining and set the bullet to ready
		//void reset()
		//{
			//std::for_each(mBullets.begin(), mBullets.end(),
			//			  [](const unique<BulletType>& bullet) { bullet.get()->setActive(false); }
			//);
		//}

		// weapon position is always local 
		void shoot(const sf::Vector2f& weaponPositions, sf::Angle weaponRotation)
		{
			if(mIterator == mBullets.end()) // looping
			{
				mIterator = mBullets.begin();
			}
			if(mIterator->get()->isActive() == false) // reinitialisation
			{
				mIterator->get()->setActive(true);
				mIterator->get()->setEnablePhysic(true);
				mIterator->get()->setActorLocation(weaponPositions);
				mIterator->get()->setActorRotation(weaponRotation);

			}

			if(mBullets.size() > 1)
				++mIterator;
		}

	private:

		List<unique<BulletType>> mBullets;
		typename List<unique<BulletType>>::iterator mIterator;
		weak<Level> mLevel;
		size_t mLength;
		// bullets managment here
	};
}
#include "bullet/BulletPool.inl"

