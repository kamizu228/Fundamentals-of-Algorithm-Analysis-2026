#include "Parser.h"
#include <algorithm>
#include <cctype>
#include <iterator>

CommandType getCommandType(const std::string& word) {
	if (word == "CREATE") return CommandType::CREATE;
	if (word == "INSERT") return CommandType::INSERT;
	if (word == "PRINT_TREE") return CommandType::PRINT_TREE;
	if (word == "CONTAINS") return CommandType::CONTAINS;
	if (word == "SEARCH") return CommandType::SEARCH;

	return CommandType::UNKNOWN;
}

Command Parser::parse(const std::string& input_command) {

	size_t semicolon = input_command.find(';');
	if (semicolon == std::string::npos) {
		Command command;
		command.error = "Очікується ';'";
		return command;
	}

	std::string command_text = input_command.substr(0, semicolon);
	std::istringstream clean_stream(command_text);

	std::string first_word;
	if (!(clean_stream >> first_word)) {
		Command command;
		command.type = CommandType::UNKNOWN;
		command.error = "Порожня команда";
		return command;
	}

	CommandType type = getCommandType(toUpper(first_word));

	if (type == CommandType::UNKNOWN) {
		Command command;
		command.type = CommandType::UNKNOWN;
		command.error = "Невідома команда";
		return command;
	}

	switch (type)
	{
	case CommandType::CREATE:
		return parseCreate(clean_stream);
	case CommandType::INSERT:
		return parseInsert(clean_stream);
	case CommandType::PRINT_TREE:
		return parsePrintTree(clean_stream);
	case CommandType::CONTAINS:
		return parseContains(clean_stream);
	case CommandType::SEARCH:
		return parseSearch(clean_stream);
	default:
		Command command;
		return command;
	}
}

std::string Parser::toUpper(std::string text) {
	for (char& c : text) {
		c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
	}
	return text;
}

bool Parser::matchesPattern(const std::vector<Token>& tokens, std::initializer_list<TokenType> expected) {
	if (tokens.size() != expected.size()) return false;
	size_t i = 0;
	for (TokenType type : expected) {
		if (tokens[i].type != type) return false;
		++i;
	}
	return true;
}

Command Parser::parseCreate(std::istringstream& stream) {
	return parseSetNameCommand(stream, CommandType::CREATE);
}

Command Parser::parsePrintTree(std::istringstream& stream) {
	return parseSetNameCommand(stream, CommandType::PRINT_TREE);
}

Command Parser::parseInsert(std::istringstream& stream) {
	return parsePointCommand(stream, CommandType::INSERT);
}

Command Parser::parseContains(std::istringstream& stream) {
	return parsePointCommand(stream, CommandType::CONTAINS);
}

Command Parser::parseSearch(std::istringstream& stream) {
	Command command;
	command.type = CommandType::SEARCH;

	std::string rest;
	std::getline(stream, rest);
	std::vector<Token> tokens = tokenize(rest);

	if (tokens.empty() || tokens[0].type != TokenType::WORD || !isValidIdentifier(tokens[0].value)) {
		command.error = "Очікується коректне ім'я набору";
		return command;
	}
	command.set_name = tokens[0].value;

	if (tokens.size() == 1) {
		command.valid = true; // SEARCH set_name; без умови
		return command;
	}

	if (tokens.size() < 3 || tokens[1].type != TokenType::WORD || toUpper(tokens[1].value) != "WHERE") {
		command.error = "Очікується WHERE та умова пошуку";
		return command;
	}
	if (tokens[2].type != TokenType::WORD) {
		command.error = "Очікується INSIDE, ABOVE_TO або NN";
		return command;
	}

	const std::string condition = toUpper(tokens[2].value);
	if (condition == "INSIDE") {
		if (!matchesPattern(tokens, {TokenType::WORD, TokenType::WORD, TokenType::WORD,
			TokenType::LEFT_PAREN, TokenType::NUMBER, TokenType::COMMA, TokenType::NUMBER,
			TokenType::RIGHT_PAREN, TokenType::COMMA, TokenType::LEFT_PAREN,
			TokenType::NUMBER, TokenType::COMMA, TokenType::NUMBER, TokenType::RIGHT_PAREN})) {
			command.error = "Очікується INSIDE (x_left, y_bottom), (x_right, y_top)";
			return command;
		}
		command.search_type = SearchType::INSIDE;
		command.x = BigInt(tokens[4].value);
		command.y = BigInt(tokens[6].value);
		command.x2 = BigInt(tokens[10].value);
		command.y2 = BigInt(tokens[12].value);
		if (command.x > command.x2 || command.y > command.y2) {
			command.error = "Неправильні межі прямокутника: лівий нижній кут повинен бути не вище і не правіше верхнього правого";
			return command;
		}
	}
	else if (condition == "ABOVE_TO") {
		if (!matchesPattern(tokens, {TokenType::WORD, TokenType::WORD, TokenType::WORD, TokenType::NUMBER})) {
			command.error = "Очікується ABOVE_TO y";
			return command;
		}
		command.search_type = SearchType::ABOVE_TO;
		command.y = BigInt(tokens[3].value);
	}
	else if (condition == "NN") {
		if (!matchesPattern(tokens, {TokenType::WORD, TokenType::WORD, TokenType::WORD,
			TokenType::LEFT_PAREN, TokenType::NUMBER, TokenType::COMMA,
			TokenType::NUMBER, TokenType::RIGHT_PAREN})) {
			command.error = "Очікується NN (x, y)";
			return command;
		}
		command.search_type = SearchType::NN;
		command.x = BigInt(tokens[4].value);
		command.y = BigInt(tokens[6].value);
	}
	else {
		command.error = "Невідома умова SEARCH: очікується INSIDE, ABOVE_TO або NN";
		return command;
	}

	command.valid = true;
	return command;
}

Command Parser::parseSetNameCommand(std::istringstream& stream, CommandType type) {
	Command command;

	command.type = type;
	if (!(stream >> command.set_name)) {
		command.error = "Очікується ім'я набору";
		return command;
	}

	if (!(command.valid = isValidIdentifier(command.set_name))) {
		command.error = "Неправильне ім'я";
		return command;
	}
	else {
		std::string extra;
		if (stream >> extra) {
			command.error = "Несподіваний текст після імені набору";
			command.valid = false;
			return command;
		}
	}

	return command;
}

bool Parser::isValidIdentifier(const std::string& name) {
	if (name.empty()) return false;

	if (!std::isalpha(static_cast<unsigned char>(name[0]))) return false;

	for (size_t i = 1; i < name.length(); i++) {
		if (!std::isalnum(static_cast<unsigned char>(name[i])) && static_cast<unsigned char>(name[i]) != '_') return false;
	}

	return true;
}

Command Parser::parsePointCommand(std::istringstream& stream, CommandType type) {
	Command command;

	command.type = type;

	std::string rest;
	std::getline(stream, rest);

	std::vector<Token> tokens = tokenize(rest);

	TokenRule rules[]{
		{ TokenType::WORD, "Очікується коректне ім'я набору" },
		{ TokenType::LEFT_PAREN, "Очікується '('" },
		{ TokenType::NUMBER, "Очікується координата x" },
		{ TokenType::COMMA, "Очікується ','" },
		{ TokenType::NUMBER, "Очікується координати y" },
		{ TokenType::RIGHT_PAREN, "Очікується ')'" }
	};

	size_t count = std::min(tokens.size(), std::size(rules));
	for (size_t i = 0; i < count; i++) {
		if (tokens[i].type != rules[i].type) {
			command.error = rules[i].error;
			return command;
		}
	}

	if (tokens.size() < std::size(rules)) {
		command.error = rules[tokens.size()].error;
		return command;
	}
	else if (tokens.size() > std::size(rules)) {
		command.error = "Несподіваний текст після координат";
		return command;
	}

	command.set_name = tokens[0].value;

	command.x = BigInt(tokens[2].value);
	command.y = BigInt(tokens[4].value);

	command.valid = true;

	return command;
}

std::vector<Token> Parser::tokenize(const std::string& text) {
	std::vector<Token> tokens;

	size_t i = 0;
	while (i < text.length()) {
		if (std::isspace(static_cast<unsigned char>(text[i]))) {
			i++;
			continue;
		}
		if (text[i] == '(') {
			tokens.push_back({ TokenType::LEFT_PAREN, "(" });
			i++;
			continue;
		}
		if (text[i] == ',') {
			tokens.push_back({ TokenType::COMMA, "," });
			i++;
			continue;
		}
		if (text[i] == ')') {
			tokens.push_back({ TokenType::RIGHT_PAREN, ")" });
			i++;
			continue;
		}
		if (std::isalpha(static_cast<unsigned char>(text[i]))) {
			size_t start = i;
			while (i < text.length() && (std::isalnum(static_cast<unsigned char>(text[i])) || text[i] == '_')) {
				i++;
			}
			std::string word = text.substr(start, i - start);
			tokens.push_back({ TokenType::WORD, word });
			continue;
		}

		bool numberStart = std::isdigit(static_cast<unsigned char>(text[i])) || (text[i] == '-' && i + 1 < text.length() && std::isdigit(static_cast<unsigned char>(text[i + 1])));
		if (numberStart) {
			size_t start = i;
			if (text[i] == '-') {
				i++;
			}

			while (i < text.length() && std::isdigit(static_cast<unsigned char>(text[i]))) {
				i++;
			}
			std::string number = text.substr(start, i - start);
			tokens.push_back({ TokenType::NUMBER, number });
			continue;
		}

		else { tokens.push_back({ TokenType::INVALID, std::string(1, text[i]) });  i++; }
	}
	return tokens;
}
