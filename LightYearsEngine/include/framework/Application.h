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

        virtual ~Application() = default;

        void run(); // integrate the tick method logic

        //here we need to create different kind of level
        template <typename LevelType>
        weak<LevelType> loadLevel(); // load what to run

        sf::Vector2u getWindowSize() const;

        sf::RenderWindow& getWindow();

        virtual void tick(float deltaTime);

    private:
        void render();

        //virtual void tickInternal(float deltaTime);
        virtual void renderInternal();

        // member variables
        float mTargetFrameRate; // frames per second
        sf::Clock mTickClock;
        sf::RenderWindow mWindow;
        shared<Level> mLevel;
    };
}

#include "framework/Application.inl"