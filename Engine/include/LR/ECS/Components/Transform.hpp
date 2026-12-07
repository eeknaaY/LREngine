#ifndef LRTRANSFORMCOMPONENT_HPP
#define LRTRANSFORMCOMPONENT_HPP

#include "Component.hpp"

#include <glm/vec3.hpp>

namespace LR::Components {

	class Transform : public Component {
	public:
		glm::vec3 Position = glm::vec3(0);

		size_t GetSize() const override {
			return sizeof(*this);
		}

	};
}


#endif