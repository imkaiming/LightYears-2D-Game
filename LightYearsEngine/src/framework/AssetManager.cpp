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
		//LOG("path: %s", paths);

		// checking if the textue is already loaded
		auto it = mTextureMap.find(path); // return a iterator
		if(it != mTextureMap.end())
		{
			shared<sf::Texture> sharedTexture = it->second.lock();
			if(sharedTexture)
			{
				return sharedTexture;
			} else
			{
				mTextureMap.erase(it);
			}
		}

		shared<sf::Texture> newTexture{std::make_shared<sf::Texture>()};

		if(!newTexture->loadFromFile(mRootDirectory + path))
		{
			//std::cerr << "Failed to load texture : " << path << std::endl;
			throw std::runtime_error("Failed to load texture: " + path);
			return nullptr; // not found
		}

		mTextureMap[path] = newTexture;// if its the first time we loaded it
		return newTexture;
	}

	void AssetManager::setAssetRootDirectory(const std::string& path)
	{
		mRootDirectory = path;
	}

	std::string AssetManager::extractFileName(const std::string& path)
	{
		size_t pos = path.find_last_of("/");
		 if (pos != std::string::npos) 
			return path.substr(pos + 1);
		return path;
	}

	void AssetManager::printAll()
	{
		PRINT("=========Loaded textures=========");
		for(const auto& elem : mTextureMap)
		{
			if(elem.second.lock()) // checking if valid
			{
				PRINT(" ref Num = " << elem.second.use_count() << " : " << extractFileName(elem.first));
			}
		}
		PRINT("=================================");
	}
}