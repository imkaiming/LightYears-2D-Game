#pragma once
#include <SFML/Graphics.hpp>

namespace ly
{

	class Application
	{
	public:
		Application();
		~Application();

		void run();
	private:
		void tick(float deltaTime);
		virtual void tickInternal(float deltaTime);
		void renderInternal();
		virtual void render();
		float mTargetFrameRate; // frames per second
		sf::Clock mTickClock;
		sf::RenderWindow mWindow;
	};

}