#include "framework/AssetConfig.h"

//#include <stdexcept>
//#include <fstream>
//#include <variant>
//#include <sstream>
//#include <algorithm>

#include <algorithm> // for std::find
#include <fstream> // for std::ifstream
#include <cassert> // for assert()
#include <cctype> // for isdigit()

namespace ly
{

	//AssetConfig* AssetConfig::instance = nullptr;
	//using jsonValue = std::variant<std::string, int, double, bool>;
	AssetConfig* AssetConfig::instance = nullptr;

	AssetConfig& AssetConfig::getInstance()
	{
		static AssetConfig instance;
		return instance;
	}

	void AssetConfig::loadResourceFromFile(const std::string& jsonPath)
	{
		std::ifstream file(jsonPath);
		if(!file.is_open())
		{
			throw std::runtime_error("Cannot open asset config file: " + jsonPath);
		}

		// Lire tout le fichier
		std::string json((std::istreambuf_iterator<char>(file)),
						 std::istreambuf_iterator<char>());

		// Parser les sections
		parseSection(json, "textures");
		parseSection(json, "sounds");
		parseSection(json, "fonts");

	}



	std::string ly::AssetConfig::parseJsonString(const std::string& json, const std::string& key) const
	{
		return std::string();
	}
	void ly::AssetConfig::parseSection(const std::string& json, const std::string& section)
	{
		std::string sectionStart = "\"" + section + "\""; // start between "..."
		size_t sectionPos = json.find(sectionStart);
		assert(sectionPos == std::string::npos && "sectionPos is not in the JSON file.");

		// where the section start
		size_t braceStart = json.find("{", sectionPos);
		assert(braceStart == std::string::npos && "section doesnt start in the JSON file");

		int braceCount = 1;
		size_t pos = braceStart + 1;

		// the end of the json object
		while(pos < json.length() && braceCount > 0)
		{
			if(json[pos] == '{') braceCount++;
			else if(json[pos] == '}') braceCount--;
			pos++;
		}

	}
	const std::string& AssetConfig::getResource(const std::string& resource) const
	{
		//const std::string found = texturePaths.at(resource);
		//if(found != "")
		//	return found.c_str();
		//else
		//	throw std::runtime_error("cannot find resource : " + resource);
		const auto it = mResourcePaths.find(resource);
		if(it == mResourcePaths.end())
			throw std::runtime_error("cannot find resource : " + resource);

		return it->second;
	}

}