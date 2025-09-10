#include "bullet/Bullet.h"
#include "framework/Actor.h"

namespace ly
{
	Bullet::Bullet(Level* level, shared<sf::Texture> texture, float speed):
		Actor{level, texture}, mSpeed{speed}, mIsActive{false}
	{
		setActive(false);
	}

	void Bullet::beginPlay()
	{
		Actor::beginPlay();
		
	}

	void Bullet::tick(float deltaTime)
	{
		//Actor::tick(deltaTime);
		if(!mIsActive) return;
		move(deltaTime);
		if(isOutOfWindowBounds())
		{
			//toDestroy();
			//setActive(false);
			setActive(false);

		}
	}

	//void Bullet::reset()
	//{
	//	setActive(false);
	//	// set position, rotation according to weapon
	//	// turn on la texture
	//	// setactive
	//}

	//void Bullet::render(sf::RenderWindow& window)
	//{
	//	LOG("render window in bullet");
	//	Actor::render(window);
	//}

	bool Bullet::isActive() const
	{
		return mIsActive;
	}

	// a bullet is default to false. its set to true right before shooting.
	// it return to false when the bullets end its life
	void Bullet::setActive(bool isActive)
	{
		if(isActive)
		{
			getSprite().setColor(sf::Color(255, 255, 255, 255));
		} else
		{
			getSprite().setColor(sf::Color(255, 255, 255, 0));
		}
		//LOG("isActive = %d", isActive);
		mIsActive = isActive;
	}

	//void Bullet::setActorLocation(const sf::Vector2f& location)
	//{
	//	LOG("location.x = %.f", location.x);
	//	LOG("location.y = %.f", location.y);
	//	Actor::setActorLocation(location);
	//	//getSprite().setPosition(location);
	//}

	void Bullet::move(float deltaTime)
	{
		if(!mIsActive) return;
		Actor::addActorLocationOffset(getActorForwardDirection() * mSpeed * deltaTime);
		//LOG("x = %.f", getActorLocation().x);
		//LOG("y = %.f", getActorLocation().y);
	}
}