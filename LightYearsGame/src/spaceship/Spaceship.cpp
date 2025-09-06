#include "spaceship/Spaceship.h"


namespace ly
{
	Spaceship::Spaceship(Level* mLevel, shared<sf::Texture> texture, float speed) 
		: Actor{mLevel, texture},
		mVelocity{}, mSpeed{speed} //,mSpeed{20.f}
	{

	}

	void Spaceship::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		addActorLocationOffset(mVelocity);
	}

	void Spaceship::render(sf::RenderWindow& window)
	{
		Actor::render(window);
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