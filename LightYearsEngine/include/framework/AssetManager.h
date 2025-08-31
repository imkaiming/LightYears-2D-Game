#pragma once

#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Keyboard.hpp>

#include "framework/Core.h"

namespace ly
{
	// singleton 
	class AssetManager
	{
	public:
		static AssetManager& getInstance();

		// prevent the singleton to be duplicate
		AssetManager(const AssetManager&) = delete; // copy constructor
		AssetManager& operator=(AssetManager&) = delete; // copy by assignation
		AssetManager(AssetManager&&) = delete; // move constructor
		AssetManager& operator=(AssetManager&&) = delete; // move by assignation

		shared<sf::Texture> loadTexture(const std::string& path);
		void printAll();
		void setAssetRootDirectory(const std::string& path);
	private:

		std::string extractFileName(const std::string& path);
		AssetManager() = default;
		~AssetManager() = default;

		dictionnary<std::string, weak<sf::Texture>> mTextureMap;
		// using weak pointers so the dictionnary doesnt hold a reference of the texture 
		// only the living actors hold a reference 
		std::string mRootDirectory{};
	};
}