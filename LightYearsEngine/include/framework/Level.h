#pragma once
#include "framework/Core.h"

#include <SFML/Graphics.hpp>

namespace ly
{// eviter les dependances circulaires. Compilation plus rapide
	class Actor;
	class Application; // forward declaration : utile pour les pointeurs ou les references

	class Level
	{
	public:
		Level(Application* mMasterApp);
		virtual ~Level();

		void tickInternal(float deltaTime);
		void beginPlayInternal();
		void render(sf::RenderWindow& window);

		template<typename ActorType>
		weak<ActorType> SpawnActor();

	private:

		void processPendingActors();
		void updateActors(float deltaTime);

		void beginPlay();
		void tick(float deltaTime);

		bool mBeginPlay;

		// list of temporary actors waiting to be spawn
		// we dont want the mActors list to change its size
		// while iterating throught it
		// we will add the temp actors in the next tick
		List<shared<Actor>> mPendingActors;

		Application* mMasterApp; // circular ownership
		List<shared<Actor>> mActors;
	};
}
#include "framework/Level.inl"
