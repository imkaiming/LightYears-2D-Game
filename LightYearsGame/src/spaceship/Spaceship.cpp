#include "spaceship/Spaceship.h"


namespace ly
{
	Spaceship::Spaceship(Level* mMasterLevel, shared<sf::Texture> texture)
		: Actor{mMasterLevel, texture},
		mVelocity{}
	{

	}
	void Spaceship::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		addActorLocationOffset(mVelocity);
	}
	void Spaceship::setVelocity(const sf::Vector2f velocity)
	{
		mVelocity = velocity;
	}

	sf::Vector2f Spaceship::getVelocity() const
	{
		return mVelocity;
	}
}