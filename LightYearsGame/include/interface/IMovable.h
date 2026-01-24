#pragma once
//#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Vertex.hpp>
namespace ly
{
	class IMovable
	{
	public:
		virtual ~IMovable() = default;
		virtual void updatePosition() = 0;
		virtual void updateRotation() = 0;
		virtual void setSpeed(const float speed) = 0;
		virtual float getSpeed() const = 0;
		virtual void setVelocity(const sf::Vector2f velocity) = 0;
		virtual sf::Vector2f getVelocity() const = 0;
	};
}