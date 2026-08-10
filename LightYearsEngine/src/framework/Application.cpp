#include "framework/Application.h"
#include "framework/Level.h"
#include "framework/PhysicSystem.h"
#include "framework/TimerManager.h"

namespace ly
{
    Application::Application(unsigned int windowWidth, unsigned int windowHeight, const std::string& title,
        std::uint32_t style)
        : mWindow{sf::VideoMode({windowWidth, windowHeight}), title, style},
          mTargetFrameRate{60.f},
          mTickClock{}, mLevel{nullptr}
    {
    }

    // run the program as long as the window is open
    void Application::run()
    {
        // A fixed fps tick implementation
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

                /* add the events here... */
            }

            float deltaTime = mTickClock.restart().asSeconds(); // returns the amount of elasped time
            accumulatedTime += deltaTime;

            while(accumulatedTime > targetDeltaTime)
            {
                accumulatedTime -= targetDeltaTime;
                tick(targetDeltaTime);
            }
            render();

            // console out the actual frame rate
            // LOG("ticking at frame rate %.f", 1.f / deltaTime);
        }
    }


    // this is the opportunity to re-implement and the child class is
    // in charge if whats happening  the tick function
    void Application::tick(float deltaTime)
    {
        if(mLevel)
        {
            mLevel->tick(deltaTime);
        }
        TimerManager::get().updateTimer(deltaTime);
        PhysicSystem::getInstance().update(deltaTime);
    }

    // system tick level
    //void Application::tickInternal(float deltaTime)
    //{

    //}


    // template function. we set up what needs to be done
    // and then the step is overwritten by the clients.
    // the order is important
    void Application::render()
    {
        mWindow.clear();
        renderInternal();
        mWindow.display();
    }

    void Application::renderInternal()
    {
        if(!mLevel)
            return;
        mLevel->render(mWindow);

        //	sf::RectangleShape rect{sf::Vector2f{100, 100}};
        //	rect.setFillColor(sf::Color::Green);
        //	rect.setOrigin(sf::Vector2f{50, 50});
        //	rect.setPosition(sf::Vector2f{
        //		mWindow.getSize().x / 2.f,
        //		mWindow.getSize().y / 2.f}
        //		);
        //	mWindow.draw(rect);
    }

    sf::Vector2u Application::getWindowSize() const
    {
        return mWindow.getSize();
    }

    sf::RenderWindow& Application::getWindow()
    {
        return mWindow;
    }
}