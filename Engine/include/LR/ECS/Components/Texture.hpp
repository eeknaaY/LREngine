#ifndef LRTEXTURECOMPONENT_HPP
#define LRTEXTURECOMPONENT_HPP

#include "Component.hpp"

#include "../../Graphics/Shader.hpp"

namespace LR::Components {

	class Texture : public Component {
	public:
		size_t GetSize() const override {
			return sizeof(*this);
		}

		std::shared_ptr<LR::Shader> Shader;

	};
}


#endif