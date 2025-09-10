#pragma once
#include "framework/Application.h"

// forward declaration
ly::Application* GetApplication();

namespace ly
{
	class Actor;
	class Player;
	class Spaceship; // temp
	class GameApplication:public Application
	{
	public:
		GameApplication();
		~GameApplication();

		void tick(float deltaTime) override;
	private:
		weak<Spaceship> meteor2; // temp
		float counter;
		weak<Player> player;
		weak<Level> mLevel;
	};
}


//void GameApplication::testSingleton()
//{
//	auto& am1 = ResourceCache::getInstance();
//	auto& am2 = ResourceCache::getInstance();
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