#include "framework/Application.h"
#include "framework/Core.h"
//#include <iostream>


namespace ly
{
	Application::Application():
		mWindow{sf::VideoMode({440, 440}), "Light Years"},
		mTargetFrameRate{60.f},
		mTickClock{}
	{

	}

	Application::~Application() {}

	// run the program as long as the window is open
	void Application::run()
	{
		float accumulatedTime = 0.f;
		float targetDeltaTime = 1.f / mTargetFrameRate; // 1.f / 60.f = ~0.0166 s = ~16.666 ms

		mTickClock.restart();

		while(mWindow.isOpen())
		{
			// check all the window's events that were triggered since the last iteration of the loop
			while(const std::optional event = mWindow.pollEvent())
			{

				// "close requested" event: we close the window
				if(event->is<sf::Event::Closed>())
					mWindow.close();
			}

			float deltaTime = mTickClock.restart().asSeconds();
			accumulatedTime += deltaTime; // returns the amount of elasped time 

			while(accumulatedTime > targetDeltaTime)
			{
				accumulatedTime -= targetDeltaTime;
				tick(targetDeltaTime);
				renderInternal();
			}
			// to see the actual frame rate
			//std::cout << "ticking at framerate: " << 1.f / deltaTime << std::endl;

		}

	}

	// this is the opportunity to re-implement and the child class is 
	// in charge if whats happening  the tick function
	void ly::Application::tickInternal(float deltaTime)
	{
		tick(deltaTime);
	}

	void ly::Application::tick(float deltaTime)
	{
		//std::cout << "ticking at framerate: " << 1.f / deltaTime << std::endl;
		//printf("ticking at framerate: %.f\n", 1.f / deltaTime);
		LOG("ticking at framerate: %.f", 1.f / deltaTime);

	}


	// template function. we set up what needs to be done
	// and then the step is overwritten by the clients.
	// the order is important
	void ly::Application::renderInternal()
	{
		mWindow.clear();
		render();
		mWindow.display();
	}

	void ly::Application::render()

	{
		sf::RectangleShape rect{sf::Vector2f{100, 100}};
		rect.setFillColor(sf::Color::Green);
		rect.setOrigin(sf::Vector2f{50, 50});
		rect.setPosition(sf::Vector2f{
			mWindow.getSize().x / 2.f,
			mWindow.getSize().y / 2.f}
			);
		mWindow.draw(rect);
		
	};


}