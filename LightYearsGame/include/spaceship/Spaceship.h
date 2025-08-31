#pragma once
#include "framework/Actor.h"
#include "framework/Core.h"
#include "interface/IMovable.h"
#include "interface/IShootable.h"

namespace ly
{
	class Spaceship: public Actor, public IMovable, public IShootable
	{
	public:
		Spaceship(Level* mMasterLevel, shared<sf::Texture> texture);
		virtual void tick(float deltaTime) override;

		// IMOVABLE
		void move() override;
		void setSpeed(const float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;

		// ISHOOTABLE
		void shoot();
		bool canShoot() const;
		void setFireRate(float fireRate);
		float getFireRate() const;

	protected:

		bool mCanShoot;
		sf::Vector2f mVelocity;
		float mSpeed, mFireRate;
	};
}