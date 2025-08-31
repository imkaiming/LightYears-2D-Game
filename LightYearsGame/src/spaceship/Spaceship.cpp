#include "spaceship/Spaceship.h"


namespace ly
{
	Spaceship::Spaceship(Level* mMasterLevel, shared<sf::Texture> texture)
		: Actor{mMasterLevel, texture},
		mVelocity{}, mSpeed{20.f}, mFireRate{1.f}, mCanShoot{true}
	{

	}

	void Spaceship::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		addActorLocationOffset(mVelocity);
	}

	// IMOVABLE 

	void Spaceship::move()
	{
		// @TODO
	}

	void Spaceship::setVelocity(const sf::Vector2f velocity)
	{
		mVelocity = velocity;
	}

	sf::Vector2f Spaceship::getVelocity() const
	{
		return mVelocity;
	}

	void Spaceship::setSpeed(const float speed)
	{
		mSpeed = speed;
	}

	float Spaceship::getSpeed() const
	{
		return mSpeed;
	}

	// ISHOOTABLE

	void Spaceship::shoot()
	{
		//@TODO
	}

	bool Spaceship::canShoot() const
	{
		return mCanShoot;
	}

	void Spaceship::setFireRate(float fireRate)
	{
		mFireRate = fireRate;
	}

	float Spaceship::getFireRate() const
	{
		return mFireRate;
	}
}