#pragma once
#include "framework/Actor.h"

namespace ly
{
	template<typename ActorType>
	weak<ActorType> Level::SpawnActor()
	{

		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor");

		//shared<ActorType> newActor{new ActorType{this}};
		//mPendingActors.push_back(newActor);

		shared<ActorType> newActor = std::make_shared<ActorType>(this);
		mPendingActors.push_back(newActor);

		return newActor;

	}
}