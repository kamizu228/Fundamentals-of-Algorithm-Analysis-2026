#pragma once

#include "Types.h"
#include <initializer_list>
#include <sstream>
#include <vector>

// Відповідає лише за розбір тексту команд, без виконання дій над деревом.
class Parser {
public:
	Command parse(const std::string& input_command);

private:
	std::string toUpper(std::string text);
	bool matchesPattern(const std::vector<Token>& tokens, std::initializer_list<TokenType> expected);

	Command parseCreate(std::istringstream& stream);
	Command parsePrintTree(std::istringstream& stream);
	Command parseInsert(std::istringstream& stream);
	Command parseContains(std::istringstream& stream);
	Command parseSearch(std::istringstream& stream);

	Command parseSetNameCommand(std::istringstream& stream, CommandType type);
	bool isValidIdentifier(const std::string& name);

	struct TokenRule {
		TokenType type;
		std::string error;
	};

	Command parsePointCommand(std::istringstream& stream, CommandType type);
	std::vector<Token> tokenize(const std::string& text);
};
