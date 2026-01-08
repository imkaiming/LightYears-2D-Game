#include "VFX/Particle.h"
#include "framework/Utility.h"


namespace ly
{
	Particle::Particle(weak<Level> level, const char* textureKey): Actor{level, textureKey}, mLifeTime{1.f}, mTimer{}, mVelocity{}
	{
		setEnablePhysic(false);
	}

	void Particle::beginPlay()
	{
		Actor::beginPlay();
		mInitialColor = getSprite().getColor();
		mInitialScale = getSprite().getScale();
	}

	void Particle::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		move(deltaTime);
		fade(deltaTime);
		if(mTimer.getElapsedTime().asSeconds() >= mLifeTime)
		{
			toDestroy();
		}
	}

	void Particle::randomVelocity(float minSpeed, float maxSpeed)
	{
		mVelocity = randomUnitVector() * randomRange(minSpeed, maxSpeed);
	}

	void Particle::randomSize(float minSize, float maxSize)
	{
		float rScale = randomRange(minSize, maxSize);
		getSprite().setScale({rScale, rScale});
	}

	void Particle::randomLifeTime(float minLifeTime, float maxLifeTime)
	{
		mLifeTime = randomRange(minLifeTime, maxLifeTime);
	}

	void Particle::move(float deltaTime)
	{
		addActorLocationOffset(mVelocity * deltaTime);
	}

	void Particle::fade(float deltaTime)
	{
		float elapsedTime = mTimer.getElapsedTime().asSeconds();
		float alpha = elapsedTime / mLifeTime;

		sf::Color targetColor = mInitialColor;
		targetColor.a = 0;  

		getSprite().setColor(lerpColor(mInitialColor, targetColor, alpha));
		getSprite().setScale(lerpVector2(mInitialScale, sf::Vector2f{0.0,0.0}, alpha));
	}
}
