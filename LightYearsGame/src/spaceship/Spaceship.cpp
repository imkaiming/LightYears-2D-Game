#include "spaceship/Spaceship.h"


namespace ly
{
	Spaceship::Spaceship(Level* mMasterLevel, shared<sf::Texture> texture)
		: Actor{mMasterLevel, texture},
		mVelocity{}, mSpeed{20.f}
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
		// need updateIA, getActorLocation() et calculer le vecteur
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

}