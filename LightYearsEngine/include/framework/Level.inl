#pragma once
#include "framework/Actor.h"
#include <type_traits>

namespace ly
{
	template<typename ActorType>
	weak<ActorType> Level::SpawnActor()
	{
		LOG("spawn actor");
		// is ActorType derived by the Actor class (is the child of)
		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor");

		//shared<ActorType> newActor{new ActorType{this}};
		//mPendingActors.push_back(newActor);

		shared<ActorType> newActor = std::make_shared<ActorType>(this);
		mPendingActors.emplace_back(newActor);

		return newActor;
	}
}