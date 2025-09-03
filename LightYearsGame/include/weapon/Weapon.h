#pragma once
#include "interface/IShootable.h"
//#include "framework/Actor.h"
#include <SFML/System/Clock.hpp>

namespace ly
{
	class Actor;
	class Weapon: public IShootable
	{
	public:
		Weapon(Actor* owner, float fireRate = 1.f, float damage = 1.f); //, int ammo = 50);

		void shoot() override;
		bool canShoot() const override;
		void setFireRate(float fireRate) override;
		float getFireRate() const override;
		float getDamage() const override;
		bool isReady() const override;


	protected:
		bool mCanShoot;
		float mFireRate, mDamage;
		//int mAmmo;
		Actor* mOwner;

	private:
		sf::Clock mCoolDownClock;
		std::string texturePath;
	};
}