#pragma once
#include "interface/IShootable.h"

#include <SFML/System/Clock.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

// weapon isnt visible itself so it hold the texture for the bullet only
namespace ly
{
	class Actor;
	class Level;
	class Weapon: public IShootable
	{
	public:
		Weapon(Level* level, Actor* owner, float fireRate, float damage, int ammoMag);
		virtual ~Weapon() = default;
		virtual void update(float deltaTime, sf::RenderWindow& window) = 0;

		virtual void shoot() = 0;
		bool canShoot() const override;

		void setFireRate(float fireRate) override;
		float getFireRate() const override;
		float getDamage() const override;
		bool isActive() const override;

	protected:

		bool mCanShoot;
		float mFireRate, mDamage;
		int mAmmoMag;
		Actor* mOwner;
		Level* mLevel;
		sf::Clock mCoolDownClock;
	};
}