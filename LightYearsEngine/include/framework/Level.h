#pragma once
#include "framework/Core.h"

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

		template<typename ActorType>
		weak<ActorType> SpawnActor();

	private:

		void processPendingActors();
		void updateActors(float deltaTime);

		void beginPlay();
		void tick(float deltaTime);

		Application* mMasterApp; // circular ownership
		bool mBeginPlay;

		List<shared<Actor>> mActors;

		// list of temporary actors waiting to be spawn
		// we dont want the mActors list to change its size
		// while iterating throught it
		// we will add the temp actors in the next tick
		List<shared<Actor>> mPendingActors;
	};
}
#include "framework/Level.inl"
