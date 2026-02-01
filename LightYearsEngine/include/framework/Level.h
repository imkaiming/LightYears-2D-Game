#pragma once
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <memory>

#include "framework/Core.h"
#include "framework/Object.h"

namespace ly
{// eviter les dependances circulaires. Compilation plus rapide
	class Actor;
	class Application; // forward declaration : utile pour les pointeurs ou les references

	class Level : public Object//, public std::enable_shared_from_this<Level>
	{
	public:
		Level(Application* app);
		virtual ~Level();

		virtual void tick(float deltaTime);
		virtual void beginPlay();
		void render(sf::RenderWindow& window);
		
		template<typename ActorType, typename... Args>
		weak<ActorType> spawnActor(Args&&... args);

		Application* getApplication() const;
		void printAll();
		sf::Vector2u getWindowSize() const;

		shared<Level> getSharedLevel();
		weak<Level> getWeakLevel();

	private:

		void processPendingActors();
		void updateActors(float deltaTime);

		//void beginPlayInternal();
		//void tickInternal(float deltaTime);

		bool mBeginPlay;

		bool isTextureExtensionFileValid(const std::string& path) const;
		bool isTexturePathValid(const std::string& texturePath) const;

		// list of temporary actors waiting to be spawn
		// we dont want the mActors list to change its size
		// while iterating throught it
		// we will add the temp actors in the next tick
		List<shared<Actor>> mPendingActors;

		Application* mApp; // circular ownership
		List<shared<Actor>> mActors;
	};
}
#include "framework/Level.inl"
