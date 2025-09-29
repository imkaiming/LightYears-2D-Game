#include "spaceship/Spaceship.h"



namespace ly
{
	Spaceship::Spaceship(weak<Level>  level, shared<sf::Texture> texture, float speed)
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

	void Spaceship::damageTaken(float amount)
	{
		mHealth.changeHealth(-amount);
	}

	void Spaceship::beginPlay()
	{
		Actor::beginPlay();
		setEnablePhysic(true);
		mHealth.onHealthChanged.addListener(getWeakFromThis(), &Spaceship::onHealthChanged); // with the parenthese we call the function, without parenthesis we are passing the function by reference
		//mHealth.onHealthChanged.broadcast(11, 89, 100);
		mHealth.onDamageTaken.addListener(getWeakFromThis(), &Spaceship::onDamageTaken);
		mHealth.onHealthEmpty.addListener(getWeakFromThis(), &Spaceship::explode); 
		//selfReference = getWeakFromThis();
		//std::function<void(float, float)> func = [](float var1, float var2)
		//{
		//	LOG("value of var1 is : %f", var1);
		//	LOG("value of var2 is : %f", var2);
		//};

		//func(12.f, 24.f);
	}

	void Spaceship::onHealthChanged(float amount, float health, float maxHealth)
	{
		LOG("health changed by : %f, and is now : %f/%f", amount, health, maxHealth);
	}

	void Spaceship::onDamageTaken(float amount, float health, float maxHealth)
	{
	}

	void Spaceship::explode()
	{
		toDestroy();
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