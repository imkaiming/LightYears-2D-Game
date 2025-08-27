#include "framework/AssetManager.h"


namespace ly
{
	AssetManager& AssetManager::getInstance()
	{
		//LOG("getInstance() called");
		static AssetManager instance; // initialized only once with static keyword
		return instance;
	}


	shared<sf::Texture> AssetManager::loadTexture(const std::string& path)
	{
		std::cout << "path :" << path << std::endl;
		auto found = mTextureMap.find(path); // return a iterator
		if(found != mTextureMap.end())
		{
			return found->second; // if the texture already been loaded one
		}

		shared<sf::Texture> newTexture{std::make_shared<sf::Texture>()};

		if(!newTexture->loadFromFile(path))
		{
			//std::cerr << "Failed to load texture : " << path << std::endl;
			throw std::runtime_error("Failed to load texture: " + path);
			return nullptr; // not found
		}

		return mTextureMap[path] = newTexture;// if its the first time we loaded it

	}
}