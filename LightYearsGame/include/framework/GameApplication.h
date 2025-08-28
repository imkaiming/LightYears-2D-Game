#pragma once
#include <framework/Application.h>
#include <framework/Level.h>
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
		weak<Level> currentLevel;
	};
}


//void GameApplication::testSingleton()
//{
//	auto& am1 = AssetManager::getInstance();
//	auto& am2 = AssetManager::getInstance();
//
//	std::cout << "Address 1: " << &am1 << std::endl;
//	std::cout << "Address 2: " << &am2 << std::endl;
//
//	if(&am1 == &am2)
//	{
//		std::cout << "Singleton OK" << std::endl;
//	} else
//	{
//		std::cout << "Singleton FAILED!" << std::endl;
//	}
//}