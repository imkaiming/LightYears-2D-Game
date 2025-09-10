#include "framework/AssetConfig.h"
//#include "framework/Utility.h"

#include <fstream>
#include <iostream> 


namespace ly
{

	//AssetConfig* AssetConfig::instance = nullptr;
	//using jsonValue = std::variant<std::string, int, double, bool>;
	//AssetConfig* AssetConfig::instance = nullptr;

	AssetConfig& AssetConfig::getInstance()
	{
		static AssetConfig instance;
		return instance;
	}

	void AssetConfig::loadFromFile(const std::string& jsonPath)
	{
		std::ifstream file(jsonPath);
		if(!file.is_open())
		{
			throw std::runtime_error("Cannot open asset config file: " + jsonPath);
		}

		json j;
		try
		{
			file >> j;
		} catch(const json::parse_error& e)
		{
			throw std::runtime_error("JSON parse error : " + std::string(e.what()));
		}

		// Parser les sections
		loadSection(j, "texture");
		loadSection(j, "sound");
		loadSection(j, "font");

		PRINT("Loaded " << mResourcePaths.size() << " resources from " << jsonPath << "\n");
	}

	void ly::AssetConfig::loadSection(const json& jsonObj, const std::string& section)
	{
		if(!jsonObj.contains(section))
		{
			throw std::runtime_error("Warning: Section '" + section + "' not found in json");
			return;
		} else if(!jsonObj[section].is_object())
		{
			throw std::runtime_error("Warning: Section '" + section + "' is not an object");
			return;
		}

		for(auto& [key, value] : jsonObj[section].items())
		{
			if(value.is_string())
			{
				//LOG("(section + . + key).c_str() %s", (section + "." + key).c_str());
				mResourcePaths[(section + "." + key).c_str()] = value.get<std::string>();
			} else
			{
				throw std::runtime_error("Warning: value for key '" + key + "' is not a string");
			}
		}

	}
	const std::string& AssetConfig::getResource(const char* key) const
	{
		std::string keyStr(key);
		return getResource(keyStr);
	}

	const std::string& AssetConfig::getResource(const std::string& key) const
	{
		//LOG("key = %s", key);
		const auto it = mResourcePaths.find(key);
		if(it == mResourcePaths.end())
			throw std::runtime_error("cannot find resource : " + key);

		return it->second;
	}

	void AssetConfig::printAll() const
	{
		LOG("========= AssetConfig printAll mResourcePaths =========\n");
		for(const auto& key : mResourcePaths)
		{
			PRINT(key.first << "\t\t : " << key.second);
		}
		LOG("=======================================================\n\n");
	}

}