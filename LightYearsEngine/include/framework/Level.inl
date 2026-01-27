#pragma once
#include <type_traits>
#include "framework/Actor.h"

namespace ly
{
	template<typename ActorType, typename... Args> // variadic arguments
	weak<ActorType> Level::spawnActor(Args&&... args)
	{
		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor"); // is ActorType derived by the Actor class (is the child of)

		shared<ActorType> newActor = std::make_shared<ActorType>(this->weak_from_this(), std::forward<Args>(args)...);
		mPendingActors.emplace_back(newActor);
		return newActor;

	}
}

//new Actor { new ActorType {this} }; calling class initializer
//new Actor { new ActorType (this) }; calling class constructor with one parameter