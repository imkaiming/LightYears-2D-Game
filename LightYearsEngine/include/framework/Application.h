#pragma once

#include <SFML/Graphics.hpp>
#include "framework/Core.h"


namespace ly
{
	class Level;

	class Application
	{
	public:
		Application(unsigned int windowWidth, unsigned int windowHeight, const std::string& title, std::uint32_t style);
		~Application();

		void run(); // integrate the tick method logic

		//here we need to create different kind of level 
		template<typename LevelType>
		weak<LevelType> loadLevel(); // load what to run

		sf::Vector2u getWindowSize() const;

	private:
		void tickInternal(float deltaTime);
		void renderInternal();

		virtual void tick(float deltaTime);
		virtual void render();

		// member variables
		float mTargetFrameRate; // frames per second
		sf::Clock mTickClock;
		sf::RenderWindow mWindow;
		shared<Level> currentLevel;
	};

}

#include "framework/Application.inl"