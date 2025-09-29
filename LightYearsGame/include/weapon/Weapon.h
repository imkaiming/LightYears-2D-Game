#pragma once
#include "interface/IShootable.h"
#include "framework/Actor.h"

#include <SFML/System/Clock.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

// weapon isnt visible itself so it hold the texture for the bullet only
namespace ly
{
	//class Actor;
	class Level;
	class Weapon: public Actor, public IShootable
	{
	public:
		Weapon(weak<Level> level, shared<sf::Texture> texture, weak<Actor> owner, float fireRate, float damage, int ammoMag);
		~Weapon() override = default;

		virtual void tick(float deltaTime) = 0;
		virtual void render(sf::RenderWindow& window) = 0;

		virtual void shoot() = 0;
		bool canShoot() const override;

		void setFireRate(float fireRate) override;
		float getFireRate() const override;
		weak<Actor> getOwner() const { return mOwner; };
		float getDamage() const override;
		bool isActive() const override;
		sf::Clock getClock() const;

	protected:
		float mFireRate;
		float mDamage;
		bool mCanShoot;
		int mAmmoMag;
		weak<Actor> mOwner;
		//weak<Level> mLevel;
		sf::Clock mCoolDownClock;

	};
}