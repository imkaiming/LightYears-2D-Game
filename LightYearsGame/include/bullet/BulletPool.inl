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

		mBullets.reserve(length);
		std::generate_n(std::back_inserter(mBullets), mLength,
						[level, weapon] { return std::make_unique<BulletType>(level, weapon.lock()->getTeamId(), weapon.lock()->getDamage()); }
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