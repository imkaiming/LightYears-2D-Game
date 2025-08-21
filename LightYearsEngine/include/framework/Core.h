#pragma once

#include <stdio.h>
#include <memory>
#include <vector>
#include <map>
#include <unordered_map>

namespace ly
{
	// smartpointers
	template<typename T>
	using unique = std::unique_ptr<T>; // only one owner

	template<typename T>
	using shared = std::shared_ptr<T>; // multiples owners overhead by counting

	template<typename T>
	using weak = std::weak_ptr<T>; // no owners only observers no overhead

	template<typename T>
	using List = std::vector<T>;
	
	// this is an ordered map
	// Pr is a predicat/rule that sort the map
	template<typename key, typename val, typename Pr = std::less<key>>
	using Map = std::map<key, val, Pr>;
	

	// the hash takes an object and returns an unique index
	template<typename key, typename val, typename Hasher = std::hash<key>>
	using Dictionnary = std::unordered_map<key, val, Hasher>;
	
	
	
	
	
#define LOG(M,...) printf(M "\n", ##__VA_ARGS__)
}