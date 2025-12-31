#include "spaceship/Spaceship.h"



namespace ly
{
	Spaceship::Spaceship(weak<Level>  level, float speed)
		: Actor{level, AssetKey::Texture::PLAYER},
		mVelocity{}, mSpeed{speed}, mHealth{100.f, 100.f}
	{

	}

	Spaceship::Spaceship(weak<Level>  level, const char* textureKey, float speed)
		: Actor{level, textureKey},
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
		// with the parenthese we call the function, without parenthesis we are passing the function by reference
		mHealth.onHealthChanged.addListener(getWeakFromThis(), &Spaceship::onHealthChanged);
		mHealth.onDamageTaken.addListener(getWeakFromThis(), &Spaceship::onDamageTaken);
		mHealth.onHealthEmpty.addListener(getWeakFromThis(), &Spaceship::explode);
		//selfReference = getWeakFromThis();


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