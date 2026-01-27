#include "gameplay/HealthComponent.h"
//#include "framework/Core.h"

#include <algorithm>


namespace ly
{
	HealthComponent::HealthComponent(float health, float maxHealth): mHealth{health}, mMaxHealth{maxHealth}, mAlive{true}
	{
	}

	void HealthComponent::changeHealth(float amount)
	{
		if(amount == 0.0) return;
		if(!isAlive()) return;

		mHealth = std::clamp(mHealth + amount, 0.0f, mMaxHealth);


		if(amount < 0.0)
		{
			damaging(amount);


		} else if(amount > 0.0)
		{
			healing(amount);
		}

		onHealthChanged.broadcast(amount, mHealth, mMaxHealth);

		if(mHealth == 0.0)
		{
			setAlive(false);
			onHealthEmpty.broadcast();
		}

	}

	void HealthComponent::healing(float amount)
	{
		//onDamageTaken.broadcast(amount, mHealth, mMaxHealth);
		//LOG("heal: %f \thealth: %f", amount, mHealth);
	}

	void HealthComponent::damaging(float amount)
	{
		onDamageTaken.broadcast(amount, mHealth, mMaxHealth);
	}

	void HealthComponent::healthEmpty()
	{
		onHealthEmpty.broadcast();
	}

	void HealthComponent::setAlive(bool alive)
	{
		mAlive = alive;
	}

	bool HealthComponent::isAlive() const
	{
		return mAlive;
	}

	float HealthComponent::getHealth() const
	{
		return mHealth;
	}

	float HealthComponent::getMaxHealth() const
	{
		return mMaxHealth;
	}
}