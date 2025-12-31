#pragma once

#include "framework/Core.h"

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

/**
* AssetLookUp is responsible to look up the resources in the JSON file
* and to parse them into a reusable key value map so we can use aliases
* instead of path.
*/

namespace ly
{
	class AssetLookUp
	{
	public:
		static AssetLookUp& getInstance();

		AssetLookUp(const AssetLookUp&) = delete; // copy constructor
		AssetLookUp& operator=(AssetLookUp&) = delete; // copy by assignation
		AssetLookUp(AssetLookUp&&) = delete; // move constructor
		AssetLookUp& operator=(AssetLookUp&&) = delete; // move by assignation

		void loadFromFile(const std::string& jsonPath);
		const std::string& getResource(const std::string& key) const;
		const std::string& getResource(const char* key) const;
		void printAll() const;

	private:

		AssetLookUp() = default;
		~AssetLookUp() = default;

		//static AssetLookUp* instance;

		void loadSection(const json& jsonObj, const std::string& section);

		Dictionary<std::string, std::string> mResourcePaths{};


	};
}