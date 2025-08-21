#pragma once
#include <framework/Application.h>

// forward declaration
ly::Application* GetApplication();

namespace ly
{
	class GameApplication:public Application
	{
	public:
		GameApplication();
		~GameApplication();

	};
}