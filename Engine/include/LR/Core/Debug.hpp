#ifndef LRDEBUG_HPP
#define LRDEBUG_HPP

#include <iostream>
#include <string_view>
#include <format>

#include "Export.hpp"

namespace LR::Core {
	class LR_API Debug {
	public:
		static void Log(const std::string_view& message, const std::string_view& title = "");
		static void LogMinor(const std::string_view& message, const std::string_view& title = "Minor Error ->");
		static void LogError(const std::string_view& message, const std::string_view& title = "Major Error ->");
	};
}

#endif