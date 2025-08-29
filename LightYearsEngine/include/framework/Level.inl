#pragma once
#include <type_traits>

namespace ly
{
	template<typename ActorType>
	weak<ActorType> Level::SpawnActor(const std::string& texturePath)
	{
		static_assert(std::is_base_of_v<Actor, ActorType>,
					  "ActorType must inherit from Actor"); // is ActorType derived by the Actor class (is the child of)

		//LOG("spawn actor from level");
		shared<sf::Texture> texture = AssetManager::getInstance().loadTexture(texturePath);
		if(texture)
		{

			shared<ActorType> newActor = std::make_shared<ActorType>(this, std::move(texture));
			mPendingActors.emplace_back(newActor);
			AssetManager::getInstance().printAll();
			return newActor;
		}
		throw std::runtime_error("texture path returns nullptr");
		//return weak<ActorType> empty{};
	}
}