#pragma once
#include <framework/Application.h>
#include <framework/Core.h>
#include "config.h"


// forward declaration
ly::Application* GetApplication();

namespace ly
{
	class GameApplication:public Application
	{
	public:
		GameApplication();
		~GameApplication();

		virtual void tick(float deltaTime) override;
	private:
		float counter;
		weak<Actor> actorToDestroy;
	};
}