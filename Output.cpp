#include "Output.h"

// Function to get the console width
size_t getConsoleWidth() {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return static_cast<size_t>(w.ws_col);
}

void Output::warning(const std::string& message) 
{ 
	size_t consoleWidth = getConsoleWidth();
    size_t lineLength = consoleWidth - 10; // Leave some margin
    size_t indentSpaces = 4; // Number of spaces to indent new lines

    std::string formattedText = autoAddSpaces(message, lineLength, indentSpaces);

	std::cout << Colors::YELLOW    << "WARNING:  " << Colors::RESET << formattedText;
}

void Output::critical(const std::string& message) 
{
	size_t consoleWidth = getConsoleWidth();
    size_t lineLength = consoleWidth - 10; // Leave some margin
    size_t indentSpaces = 4; // Number of spaces to indent new lines

    std::string formattedText = autoAddSpaces(message, lineLength, indentSpaces);
	std::cout << Colors::RED      << "CRITICAL: " << Colors::RESET << formattedText;
}

void Output::information(const std::string& message) 
{
	size_t consoleWidth = getConsoleWidth();
    size_t lineLength = consoleWidth - 10; // Leave some margin
    size_t indentSpaces = 10; // Number of spaces to indent new lines

    std::string formattedText = autoAddSpaces(message, lineLength, indentSpaces);
	std::cout << Colors::GREEN << "INFO:     " << Colors::RESET << formattedText;
}

void Output::network(const std::string& message) 
{
	size_t consoleWidth = getConsoleWidth();
    size_t lineLength = consoleWidth - 10; // Leave some margin
    size_t indentSpaces = 10; // Number of spaces to indent new lines

    std::string formattedText = autoAddSpaces(message, lineLength, indentSpaces);
	std::cout << Colors::BLUE      << "NETWORK:  " << Colors::RESET << formattedText;
}

// Function to add spaces and wrap text
std::string Output::autoAddSpaces(const std::string& input, size_t lineLength, size_t indentSpaces) {
    std::istringstream stream(input);
    std::ostringstream result;
    std::string line;
    
    bool indentNextLine = false;

    while (std::getline(stream, line)) {
        std::istringstream lineStream(line);
        std::string word;
        size_t currentLineLength = 0;

        if (indentNextLine) {
            result << std::string(indentSpaces, ' ');
            currentLineLength += indentSpaces;
        }

        while (lineStream >> word) {
            if (currentLineLength + word.length() > lineLength) {
                result << '\n' << std::string(indentSpaces, ' ');
                currentLineLength = indentSpaces;
            }
            result << word << ' ';
            currentLineLength += word.length() + 1;
        }

        result << '\n';
        indentNextLine = true;
    }

    return result.str();
}





