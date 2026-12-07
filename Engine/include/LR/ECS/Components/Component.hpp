#ifndef LRCOMPONENT_HPP
#define LRCOMPONENT_HPP

#include <vector>

namespace LR::Components {
	class Component {
	public:
		virtual ~Component() = default;
		virtual size_t GetSize() const = 0;
	};
}


#endif