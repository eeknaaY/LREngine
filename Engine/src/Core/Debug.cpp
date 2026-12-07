#include "LR/Core/Debug.hpp"

#include <iomanip>

namespace LR::Core {
	void Debug::Log(const std::string_view& message, const std::string_view& title) {
		if (title.size() == 0) {
			std::cout << message << "\n";
			return;
		}

		std::string Title = std::string(title) + " ->\t\t";

		std::cout << Title << std::setw(20) << message << "\n";
	}

	void Debug::LogMinor(const std::string_view& message, const std::string_view& title) {
		std::string yellowText = "\033[33m" + std::string(message) + "\033[0m\n";
		std::string yellowTitle = "\033[33m" + std::string(title) + "\033[0m\t\t\t";
		if (title.size() == 0) {
			std::cout << yellowText;
			return;
		}

		std::cout << yellowTitle << std::setw(20) << yellowText;
	}

	void Debug::LogError(const std::string_view& message, const std::string_view& title) {
		std::string redText = "\033[31m" + std::string(message) + "\033[0m\n";
		std::string redTitle = "\033[31m" + std::string(title) + "\033[0m\t\t\t";
		if (title.size() == 0) {
			std::cout << redText;
			return;
		}

		std::cout << redTitle << std::setw(20) << redText;
	}
}