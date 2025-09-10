#pragma once

#include <stdio.h>
#include <memory>
#include <vector>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <iostream>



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

	// if you want to avoid potential duplicates in your data structure
	template <typename Key, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>, typename Allocator = std::allocator<Key>>
	using Set = std::unordered_set<Key, Hash, KeyEqual, Allocator>;

	// the hash takes an object and returns an unique index
	template<typename key, typename val, typename Hasher = std::hash<key>>
	using Dictionary = std::unordered_map<key, val, Hasher>;


#define LOG(M,...) printf(M "\n", ##__VA_ARGS__)
	//#define PRINTLN(...) std::println(__VA_ARGS__)
#define PRINT(...) (std::cout << __VA_ARGS__ << std::endl)

}