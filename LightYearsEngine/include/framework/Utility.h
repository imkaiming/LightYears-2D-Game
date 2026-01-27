#pragma once

#include <cmath>
#include <SFML/Graphics/Vertex.hpp>


namespace ly
{
	constexpr const double M_PI = 3.14159265358979323846;

	sf::Vector2f rotationToVector(float rotation);

	template<typename T>
	float getVectorLenght(const sf::Vector2<T>& vector)
	{
		return std::sqrt(vector.x * vector.x + vector.y * vector.y);
	}

	template<typename T>
	void scaleVector(sf::Vector2<T>& vector, float amt)
	{
		vector.x *= amt;
		vector.y *= amt;
	}

	// convert vectors into unit vectors (vector length is always 1)
	template<typename T>
	void normalizeVector(sf::Vector2<T>& vector)
	{
		float magnitude = getVectorLenght<T>(vector);
		if(magnitude == 0.f) return;
		scaleVector<T>(vector, 1 / magnitude);
		//return vector;
	}

	sf::Color lerpColor(const sf::Color a, const  sf::Color b, float alpha);
	float lerpFloat(float a, float b, float alpha);
	sf::Vector2f lerpVector2(const sf::Vector2f a, const sf::Vector2f b, float alpha);
	sf::Vector2f randomUnitVector();
	float randomRange(float min, float max);
}