#ifndef LROUTOFSYNCCOMPONENT_HPP
#define LROUTOFSYNCCOMPONENT_HPP

#include "../../Core/EventSystem/Event.hpp"


namespace LR {

	class ECSArchitectureData;

	class OutOfSyncECS : public Core::Event {
	public:
		OutOfSyncECS(ECSArchitectureData& _data) : data(_data) {

		};

		ECSArchitectureData& data;

	};
}


#endif