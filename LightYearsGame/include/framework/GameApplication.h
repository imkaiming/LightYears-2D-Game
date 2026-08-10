#pragma once
#include "framework/Application.h"

// forward declaration
ly::Application* GetApplication();

namespace ly
{
    class Actor;
    class Player;
    class Spaceship;

    class GameApplication : public Application
    {
    public:
        GameApplication();
    };
}