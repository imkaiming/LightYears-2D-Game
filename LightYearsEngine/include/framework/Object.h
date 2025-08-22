#pragma once

namespace ly
{
	class Object
	{
	public:
		Object();
		~Object();

		void Destroy();
		bool IsPendingDestroy() const;

	private:
		bool mIsPendingDestroy;
	};
}