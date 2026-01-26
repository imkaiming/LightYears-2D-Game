#include "spaceship/Spaceship.h"
#include "VFX/Explosion.h"



namespace ly
{
	Spaceship::Spaceship(weak<Level>  level, float speed)
		: Actor{level, AssetKey::Texture::PLAYER},
		mVelocity{}, mSpeed{speed}, mHealth{100.f, 100.f},
		mBlinkDuration{.2f}, mBlinkTime{0.f}, mWeaponHandler{*this}
	{
		setTeamId(getNeutralTeamId());
	}

	Spaceship::Spaceship(weak<Level>  level, const char* textureKey, float speed)
		: Actor{level, textureKey},
		mVelocity{}, mSpeed{speed}, mHealth{100.f, 100.f},
		mBlinkDuration{.2f}, mBlinkTime{0.f}, mWeaponHandler{*this}
	{
	}

	void Spaceship::beginPlay()
	{
		Actor::beginPlay();
		setEnablePhysic(true);

		// with the parenthese we call the function, without parenthesis we are passing the function by reference
		mHealth.onHealthChanged.addListener(getWeakFromThis(), &Spaceship::onHealthChanged);
		mHealth.onDamageTaken.addListener(getWeakFromThis(), &Spaceship::onDamageTaken);
		mHealth.onHealthEmpty.addListener(getWeakFromThis(), &Spaceship::explode);
	}

	void Spaceship::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		addActorLocationOffset(mVelocity * deltaTime);
		updateBlink(deltaTime);
		update();
	}

	// IMOVABLE 

	void Spaceship::update()
	{
		if(mWeaponHandler.isActive())
		{
			mWeaponHandler.update(getActorLocation(), getActorRotation());
		}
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

	void Spaceship::onHealthChanged(float amount, float health, float maxHealth)
	{
		LOG("health changed by : %f, and is now : %f/%f", amount, health, maxHealth);
	}

	void Spaceship::onDamageTaken(float amount, float health, float maxHealth)
	{
		blink();
	}

	void Spaceship::explode()
	{
		shared<Explosion> explosion = std::make_shared<Explosion>();
		explosion.get()->spawnExplosion(getLevel(), getActorLocation());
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

	void Spaceship::blink()
	{

		if(mBlinkTime == 0.f)
			mBlinkTime = mBlinkDuration;
	}

	void Spaceship::updateBlink(float deltaTime)
	{
		if(mBlinkTime > 0.f)
		{
			mBlinkTime -= deltaTime;
			mBlinkTime = mBlinkTime > 0.f ? mBlinkTime : 0.f;
			float speedBlink = 2.f;
			float alpha = std::abs(std::sin(mBlinkTime * speedBlink));
			getSprite().setColor(lerpColor(sf::Color::White, sf::Color::Red, alpha));
		} else
			getSprite().setColor(sf::Color::White);

	}

	void Spaceship::fireWeapon()
	{
		//if(mWeaponHandler.isActive())
			mWeaponHandler.fireWeapon();
	}

	void Spaceship::initWeapon()
	{
		mWeaponHandler.initWeapon();
	}
}