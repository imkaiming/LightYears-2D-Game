#include "spaceship/Spaceship.h"



namespace ly
{
	Spaceship::Spaceship(Level* level, shared<sf::Texture> texture, float speed)
		: Actor{level, texture},
		mVelocity{}, mSpeed{speed}, mHealth{100.f, 100.f}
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

	void Spaceship::beginPlay()
	{
		Actor::beginPlay();
		setEnablePhysic(true);

		//std::function<void(float, float)> func = [](float var1, float var2)
		//{
		//	LOG("value of var1 is : %f", var1);
		//	LOG("value of var2 is : %f", var2);
		//};

		//func(12.f, 24.f);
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