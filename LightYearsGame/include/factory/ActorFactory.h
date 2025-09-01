//#pragma once
//
//#include <SFML/Graphics/Texture.hpp>
//#include "framework/Core.h"
//#include "framework/ResourceCache.h"
//
//namespace ly
//{
//	class Level;
//	class Bullet;
//	class ActorFactory
//	{
//		template <typename ActorType, typename... Args>
//		static shared<ActorType> createActor(Level* level, shared<sf::Texture> texturePath, Args&&... args)
//		{
//			shared<sf::Texture> texture = ResourceCache::loadTexture()
//		}
//
//		static shared<Bullet> createBullet(Level* level, const std::string& texturePath, const Vector2f& direction, float speed, float damage)
//		{
//			return ActorFactory::createActor<Bullet>(level, texturePath, direction, speed, damage);
//		}
//
//		static shared<Missile> createMissile(Level* level, const std::string& texturePath, const Vector2f& target, float speed)
//		{
//			return ActorFactory::createActor<Missile>(level, texturePath, target, speed);
//		}
//	};
//}