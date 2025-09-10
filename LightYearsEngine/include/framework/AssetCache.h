#pragma once

#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
//#include <SFML/Window/Keyboard.hpp>

#include "framework/Core.h"

/**
* AssetCache is responsible to load a texture or a resource, store the reference
* in a unordered map to see if it hasnt been load already and returns the pointer
*/

namespace ly
{
	// singleton 
	class AssetCache
	{
	public:
		static AssetCache& getInstance();

		// prevent the singleton to be duplicate
		AssetCache(const AssetCache&) = delete; // copy constructor
		AssetCache& operator=(AssetCache&) = delete; // copy by assignation
		AssetCache(AssetCache&&) = delete; // move constructor
		AssetCache& operator=(AssetCache&&) = delete; // move by assignation

		shared<sf::Texture> loadTexture(const std::string& path);
		void printAll();
		void setAssetRootDirectory(const std::string& path);

	private:

		std::string extractFileName(const std::string& path);
		AssetCache() = default;
		~AssetCache() = default;

		Dictionary<std::string, weak<sf::Texture>> mTextureMap;
		//static AssetCache* instance;
		// using weak pointers so the dictionnary doesnt hold a reference of the texture 
		// only the living actors hold a reference 
		std::string mRootDirectory{};
	};
}