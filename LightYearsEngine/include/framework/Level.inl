#pragma once
#include <type_traits>

namespace ly
{
	template<typename ActorType, typename... Args> // variadic arguments
	weak<ActorType> Level::spawnActor(const std::string& texturePath, Args&&... args)
	{
		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor"); // is ActorType derived by the Actor class (is the child of)

		shared<sf::Texture> texture = AssetCache::getInstance().loadTexture(texturePath);
		if(!texture)
			throw std::runtime_error("Cannot spawnActor : " + texturePath + " is nullptr");

		//LOG("actor created : texturePath = %s", texturePath.c_str());
		//weak<Level> level = std::make_shared<Level>(*this);
		shared<ActorType> newActor = std::make_shared<ActorType>(this->weak_from_this(), std::move(texture), args...);
		mPendingActors.emplace_back(newActor);
		return newActor;
		//return weak<ActorType> empty{};
	}
}

//new Actor { new ActorType {this} }; calling class initializer
//new Actor { new ActorType (this) }; calling class constructor with one parameter