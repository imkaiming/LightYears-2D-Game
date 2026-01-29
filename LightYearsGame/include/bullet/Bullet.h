#pragma once

#include "framework/Actor.h"
//#include "bullet/BulletPool.h"
#include "factory/BulletRuntime.h"


namespace ly
{
	//struct BulletRuntime;
	class Bullet: public Actor
	{
	public:
		//Bullet(weak<Level>  level, const char* textureKey, float speed = 1.f);
		Bullet(weak<Level>  level, const char* textureKey, float speed = 1.f, uint8_t teamId=getNeutralTeamId(), float damage = 10.f);
		~Bullet() override = default; // can't destroy a base class

		void tick(float deltaTime) override;

		bool isActive() const;
		void setActive(bool isActive);

		void onActorBeginOverlap(Actor* actor) override;
		void onActorEndOverlap(Actor* actor) override;

		void configureRuntime(const BulletRuntime& rt);
		float getDamage() const;
	protected:

		void move(float deltaTime);
		
		float mDamage, mSpeed, mBaseSpeed;
		bool mIsActive =false;
	};
}