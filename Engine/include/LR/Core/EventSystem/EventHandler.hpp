#ifndef LREVENTHANDLER_HPP
#define LREVENTHANDLER_HPP

#include "Event.hpp"
#include "../Core.hpp"

#include <unordered_map>
#include <functional>
#include <string>
#include <vector>

#include "../Export.hpp"

namespace LR::Core {
	
	class LR_API EventHandler {
	public:
		template <typename EventType> requires std::derived_from<EventType, Event>
		static void Emit(EventType* data) {
			std::string eventName = typeid(EventType).name();
			auto it = m_CallbackFunctions.find(eventName);

			if (it != m_CallbackFunctions.end()) {
				Debug::Log(std::format("{}", typeid(EventType).name()), "Emitting Event Signal");
				EventType* castedData = dynamic_cast<EventType*>(data);
				for (std::function<void(Event*)>& func : it->second) func(data);
			}

		}

		template <typename EventType> requires std::derived_from<EventType, Event>
		static void Subscribe(std::function<void(EventType*)> func) {
			std::string eventName = typeid(EventType).name();

			std::function<void(Event*)> wrapper = (
				[func_ = std::move(func)](Event* event)
				{
					func_(static_cast<EventType*>(event));
				}
			);

			auto it = m_CallbackFunctions.find(eventName);
			if (it != m_CallbackFunctions.end()) {
				m_CallbackFunctions[eventName].push_back(wrapper);
			}
			else {
				m_CallbackFunctions[eventName] = std::vector<std::function<void(Event*)>> { wrapper };
			}
		}

	private:
		inline static std::unordered_map<std::string, std::vector<std::function<void(Event*)>>>m_CallbackFunctions;

	};

}

#endif