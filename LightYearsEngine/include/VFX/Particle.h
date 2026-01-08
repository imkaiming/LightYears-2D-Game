#pragma once
#include "framework/Actor.h"


namespace ly
{
	class Particle: public Actor
	{
	public:
		Particle(weak<Level> level, const char* texturKey);
		void beginPlay() override;
		void tick(float deltaTime) override;

		void randomVelocity(float minSpeed, float maxSpeed);
		void randomSize(float minSize, float maxSize);
		void randomLifeTime(float minLifeTime, float maxLifeTime);
	private:

		
		void move(float deltaTime);
		void fade(float deltaTime);

		sf::Vector2f mVelocity;
		float mLifeTime;
		sf::Clock mTimer;
		sf::Color mInitialColor;
		sf::Vector2f mInitialScale;
	};
}