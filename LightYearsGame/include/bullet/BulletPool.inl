#pragma once
#include <type_traits>


namespace ly
{

	template<typename BulletType>
	inline BulletPool<BulletType>::BulletPool(weak<Level> level, const char* textureKey, float speed, size_t size):
		mLevel{level}//, mTextureKey{textureKey}, mSpeed{speed}
	{
		static_assert(std::is_base_of_v<Bullet, BulletType>, "BulletType must inherit from Bullet");

		mBullets.reserve(size);
		std::generate_n(std::back_inserter(mBullets), size,
						[level, textureKey, speed] { return std::make_unique<BulletType>(level, textureKey, speed); }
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