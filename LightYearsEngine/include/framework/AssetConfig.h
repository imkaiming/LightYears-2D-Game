#pragma once

#include "framework/Core.h"

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

/**
* AssetConfig is responsible to look up the resources in the JSON file
* and to parse them into a reusable key value map so we can use aliases
* instead of path.
*/

namespace ly
{
	class AssetConfig
	{
	public:
		static AssetConfig& getInstance();

		AssetConfig(const AssetConfig&) = delete; // copy constructor
		AssetConfig& operator=(AssetConfig&) = delete; // copy by assignation
		AssetConfig(AssetConfig&&) = delete; // move constructor
		AssetConfig& operator=(AssetConfig&&) = delete; // move by assignation

		void loadFromFile(const std::string& jsonPath);
		const std::string& getResource(const std::string& key) const;
		const std::string& getResource(const char* key) const;
		void printAll() const;

	private:

		AssetConfig() = default;
		~AssetConfig() = default;

		//static AssetConfig* instance;

		void loadSection(const json& jsonObj, const std::string& section);

		Dictionary<std::string, std::string> mResourcePaths{};


	};
}