#pragma once

#include "framework/Object.h"
#include "framework/Core.h"

#include <SFML/Graphics.hpp>

namespace ly
{
	class Level;
	class Actor : public Object
	{
	public:
		Actor(Level* mMasterLevel, const std::string& texturePath="");
		Actor(Actor&& other) noexcept;
		~Actor();

		void setTexture(const std::string& texturePath);
		void render(sf::RenderWindow& window);

		void beginPlayInternal();
		virtual void beginPlay();

		void tickInternal(float deltaTime);
		virtual void tick(float deltaTime);

	private:
		Level* mMasterLevel;
		bool mBeginPlay;

		sf::Sprite mSprite;
		sf::Texture mTexture; // we dont want to load the texture multiple times for each actors
	};
}