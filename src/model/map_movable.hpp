#pragma once

namespace dim {
	class MapMovable {
		public: 
			static constexpr float MAP_STEP = 0.8f;

		public:
			virtual void move_map_left() noexcept = 0;
			virtual void move_map_right() noexcept = 0;
	};
}
