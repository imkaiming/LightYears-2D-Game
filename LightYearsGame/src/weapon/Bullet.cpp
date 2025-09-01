#include "weapon/Bullet.h"


namespace ly
{

	Bullet::Bullet(Level* level, shared<sf::Texture> texture, Weapon* weapon, float speed, float damage):
		Actor{level, texture}, mSpeed{speed}, mDamage{damage}, mWeapon{weapon}
	{
		LOG("BULLET");
	}

	void Bullet::tick(float deltaTime)
	{
		Actor::tick(deltaTime);
		move(deltaTime);
	}

	float Bullet::getDamage() const
	{
		return mDamage;
	}
	void Bullet::onHit()
	{
		//mWeapon->getDamage();
	}
	void Bullet::move(float deltaTime)
	{
		addActorLocationOffset(getActorForwardDirection() * mSpeed * deltaTime);
	}
}