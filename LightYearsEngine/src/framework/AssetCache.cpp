#include "framework/AssetCache.h"
//#include "framework/Utility.h"
#include <stdexcept>

namespace ly
{
	//AssetCache* AssetCache::instance = nullptr;

	AssetCache& AssetCache::getInstance()
	{
		//LOG("getInstance() called");
		static AssetCache instance; // initialized only once with static keyword
		return instance;
	}

	shared<sf::Texture> AssetCache::loadTexture(const std::string& path)
	{
		//LOG("load texture path: %s", path.c_str());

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
				mTextureMap.erase(it); // texture is null pointer so we clean the cache
			}
		}

		// loading a new texture 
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

	void AssetCache::setAssetRootDirectory(const std::string& path)
	{
		mRootDirectory = path;
	}

	std::string AssetCache::extractFileName(const std::string& path)
	{
		size_t pos = path.find_last_of("/");
		 if (pos != std::string::npos) 
			return path.substr(pos + 1);
		return path;
	}

	void AssetCache::printAll()
	{
		PRINT("========= AssetCache Loaded textures =========");
		for(const auto& elem : mTextureMap)
		{
			if(elem.second.lock()) // checking if valid
			{
				PRINT(" count : " << elem.second.use_count() << " \t " << extractFileName(elem.first));
			}
		}
		PRINT("================================================");
	}
}