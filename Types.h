#pragma once

#include <string>
#include <boost/multiprecision/cpp_int.hpp>

// Координати можуть бути цілими числами довільної розрядності.
using BigInt = boost::multiprecision::cpp_int;

enum class CommandType {
	CREATE,
	INSERT,
	PRINT_TREE,
	CONTAINS,
	SEARCH,
	UNKNOWN
};

enum class SearchType {
	ALL,
	INSIDE,
	ABOVE_TO,
	NN
};

enum class TokenType {
	WORD,
	NUMBER,
	LEFT_PAREN,
	RIGHT_PAREN,
	COMMA,
	INVALID
};

struct Command {
	CommandType type = CommandType::UNKNOWN;
	SearchType search_type = SearchType::ALL;

	std::string set_name;
	BigInt x = 0;
	BigInt y = 0;
	BigInt x2 = 0;
	BigInt y2 = 0;

	bool valid = false;
	std::string error;
};

struct Token {
	TokenType type;
	std::string value;
};

struct Point {
	BigInt x;
	BigInt y;
};
