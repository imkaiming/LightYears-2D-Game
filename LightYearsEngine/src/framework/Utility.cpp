#include "framework/utility.h"
#include "framework/Core.h"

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



}