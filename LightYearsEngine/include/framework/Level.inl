#pragma once
#include "framework/Actor.h"
#include <type_traits>

namespace ly
{
	template<typename ActorType>
	weak<ActorType> Level::SpawnActor(const std::string& texturePath)
	{
		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor"); // is ActorType derived by the Actor class (is the child of)

		//LOG("spawn actor from level");

		shared<ActorType> newActor = std::make_shared<ActorType>(this, AssetManager::getInstance().loadTexture(texturePath));
		//shared<ActorType> newActor = std::make_shared<ActorType>(this, texturePath);
		mPendingActors.emplace_back(newActor);

		return newActor;
	}
}