#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <sys/ioctl.h>

namespace Colors {
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN = "\033[36m";
    const std::string WHITE = "\033[37m";
}

class Output {
public:
	static void warning(const std::string& message);
	static void critical(const std::string& message);
	static void information(const std::string& message);
	static void network(const std::string& message);
private:
	static std::string autoAddSpaces(const std::string& input, size_t lineLength, size_t indentSpaces);
};








