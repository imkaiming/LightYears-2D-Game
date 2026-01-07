#pragma once
#include "framework/Delegate.h"

namespace ly
{
	class HealthComponent
	{
	public:
		HealthComponent(float health, float maxHealth);

		void changeHealth(float amount);
		float getHealth() const;
		float getMaxHealth() const;
		bool isAlive() const;
		void setAlive(bool alive);

		Delegate<float, float, float> onHealthChanged;
		Delegate<float, float, float> onDamageTaken;
		Delegate<> onHealthEmpty;

	private:
		void healing(float amount);
		void damaging(float amount);
		void healthEmpty();

		bool mAlive;
		float mHealth, mMaxHealth;
	};
}