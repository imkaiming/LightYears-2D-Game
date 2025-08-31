#include "framework/utility.h"
//#include <cmath>

namespace ly
{
	//const float PI = 3.1415926535;

	sf::Vector2f rotationToVector(const float rotation) // degree to radians to vector
	{
		sf::Angle radians = sf::radians(rotation).wrapUnsigned();
		return sf::Vector2f(std::cos(radians.asRadians()),
							std::sin(radians.asRadians()));
	}

	float degreesToRadians(float degrees)
	{
		return degrees * (M_PI / 180.f);
	}

	float radiansToDegrees(float radians)
	{
		return radians * (180.f / M_PI);
	}


}