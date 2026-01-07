#pragma once

#include "framework/Actor.h"
#include "bullet/BulletPool.h"

namespace ly
{
	class Bullet: public Actor
	{
	public:
		//Bullet(weak<Level>  level, weak<Weapon> weapon, const char* textureKey, uint8_t mTeamId = getNeutralTeamId(), float speed = 1.f);
		Bullet(weak<Level>  level, const char* textureKey, uint8_t mTeamId = getNeutralTeamId(), float speed = 1.f, float damage = 1.f);
		~Bullet() override = default; // can't destroy a base class

		//void beginPlay() override;

		void tick(float deltaTime) override;
		void reset();
		bool isActive() const;
		void setActive(bool isActive);

		void onActorBeginOverlap(Actor* actor) override;
		void onActorEndOverlap(Actor* actor) override;

		float getDamage() const ;
	protected:

		void move(float deltaTime);
		//weak<Weapon> mWeapon;
		
		float mDamage;
		float mSpeed;
		bool mIsActive;
	};
}