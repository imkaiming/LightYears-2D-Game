#include "framework/utility.h"
#include "framework/Core.h"
#include <random>

namespace ly
{
	//const float PI = 3.1415926535;

	float degreesToRadians(float degrees)
	{
		return degrees * (M_PI / 180.f);
	}

	float radiansToDegrees(float radians)
	{
		return radians * (180.f / M_PI);
	}

	sf::Vector2f rotationToVector(const float rotation) // degree to radians to vector
	{
		float radians = degreesToRadians(rotation);
		return sf::Vector2f(std::cos(radians), std::sin(radians));
	}

	sf::Color lerpColor(const sf::Color a, const  sf::Color b, float alpha)
	{
		int lerpR = lerpFloat(a.r, b.r, alpha);
		int lerpG = lerpFloat(a.g, b.g, alpha);
		int lerpB = lerpFloat(a.b, b.b, alpha);
		int lerpA = lerpFloat(a.a, b.a, alpha);

		return sf::Color(lerpR, lerpG, lerpB, lerpA);
	}


	sf::Vector2f lerpVector2(const sf::Vector2f a, const sf::Vector2f b, float alpha)
	{
		int lerpX = lerpFloat(a.x, b.x, alpha);
		int lerpY = lerpFloat(a.y, b.y, alpha);

		return sf::Vector2f(lerpX, lerpY);
	}

	float lerpFloat(float a, float b, float alpha)
	{
		if(alpha > 1.f)
			alpha = 1.f;
		if(alpha < 0.f)
			alpha = 0.f;

		return a + (b - a) * alpha;
	}

	// standard method to generate random values 
	float randomRange(float min, float max)
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_real_distribution<float> distribution{min, max};
		return distribution(gen);
	}

	sf::Vector2f randomUnitVector()
	{
		float rX = randomRange(-1, 1);
		float rY = randomRange(-1, 1);
		sf::Vector2f randomVector2{rX, rY};
		normalizeVector(randomVector2);
		return randomVector2;

	}

}