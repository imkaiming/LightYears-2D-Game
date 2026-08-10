#pragma once

#include "spaceship/Spaceship.h"


namespace ly
{
	class Level;
	class  EnemySpaceship: public Spaceship
	{
	public:
		EnemySpaceship(weak<Level> level, const char* mTextureKey, float collisionDamage = 200.f);
		void tick(float deltaTime) override;

		virtual void fireWeapon() {};

	private:
		virtual void onActorBeginOverlap(Actor* other) override;

		float mCollisionDamage;
	};
}