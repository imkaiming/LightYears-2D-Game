#include "framework/Actor.h"
#include "framework/Core.h"

namespace ly
{
	Actor::Actor(Level* mMasterLevel):
		mMasterLevel{mMasterLevel},
		mBeginPlay{false}
	{

	}

	Actor::Actor(Actor&& other) noexcept
		:mBeginPlay{other.mBeginPlay},
		mMasterLevel{other.mMasterLevel}
	{
		//this->mMasterLevel = other.mMasterLevel;
		other.mMasterLevel = nullptr;
		//other.mBeginPlay = false;
	}

	Actor::~Actor()
	{
		LOG("actor destroyed");
	}

	void Actor::beginPlayInternal()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
			beginPlay();
		}

	}

	void Actor::beginPlay()
	{
		LOG("actor begin play");
	}

	void Actor::tick(float deltaTime)
	{

		LOG("actor tick");
	}

}