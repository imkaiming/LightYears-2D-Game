#pragma once
#include <algorithm>
#include <type_traits>

namespace ly
{
	template<typename BulletType>
	inline BulletPool<BulletType>::BulletPool(weak<Level> level, weak<Weapon> weapon, size_t length):
		mLevel{level}, mLength{length}
	{
		static_assert(std::is_base_of_v<Bullet, BulletType>, "BulletType must inherit from Bullet");

		shared<Weapon> w = weapon.lock();
		assert(w);

		uint8_t teamId = w->getTeamId();
		float damage = w->getDamage();

		mBullets.reserve(length);
		std::generate_n(std::back_inserter(mBullets), mLength,
						[level, teamId, damage] { return std::make_unique<BulletType>(level, teamId, damage); }
		);

		// initialisation des bullets
		std::for_each(mBullets.begin(), mBullets.end(),
					  [](unique<BulletType>& val) { val.get()->beginPlay(); });

		mIterator = mBullets.begin();

#ifdef DEBUG
		LOG("Created %zu bullets", mBullets.size());
#endif
	}
}