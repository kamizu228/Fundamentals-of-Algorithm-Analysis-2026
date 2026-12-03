#include "Parser.h"
#include "SetManager.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

bool isBlank(const std::string& text) {
	return std::all_of(text.begin(), text.end(), [](unsigned char c) {
		return std::isspace(c);
	});
}

int main() {
	Parser parser;
	SetManager manager;

	std::string input_command;
	std::string command_buffer; // буфер для накопичення команди

	std::cout << "Введіть 'help' для перегляду доступних команд або 'exit' для виходу.\n";

	while (true) {
		if (command_buffer.empty()) {
			std::cout << "> ";
		}
		else {
			std::cout << "... ";
		}

		if (!std::getline(std::cin, input_command)) break;
			
		if (command_buffer.empty() && input_command == "exit") {
			std::cout << "Програму завершено.\n";
			break;
		}

		else if (command_buffer.empty() &&  input_command == "help") {
			std::cout << "Доступні команди\n";
			std::cout << "CREATE set_name; - створення нової множини з назвою set_name.\n";
			std::cout << "INSERT set_name (x, y); - додавання нової точки з координатами (x, y) до множини set_name.\n";
			std::cout << "PRINT_TREE set_name; - виведення на екран внутрішньої структури KD-дерева, побудованого для множини set_name.\n";
			std::cout << "CONTAINS set_name (x, y); - перевірка входження точки (x, y) до множини set_name. \n";
			std::cout << "SEARCH set_name; - вивести всі точки множини.\n";
			std::cout << "SEARCH set_name WHERE INSIDE (x_left, y_bottom), (x_right, y_top); - точки всередині прямокутника.\n";
			std::cout << "SEARCH set_name WHERE ABOVE_TO y; - точки з y > заданого значення.\n";
			std::cout << "SEARCH set_name WHERE NN (x, y); - найближчі сусіди заданої точки.\n";
				
			continue;
		}
			

		else {
			if (command_buffer.empty() && isBlank(input_command)) {
				continue;
			}

			command_buffer += ' ';
		}
			
		command_buffer += input_command;

		if (command_buffer.find(';') != std::string::npos) {

			Command command = parser.parse(command_buffer);
			command_buffer.clear();

			if (!command.valid) {
				std::cout << "Error: " << command.error << '\n';
				continue;
			}

			if (command.type == CommandType::CREATE) {
				if (manager.createSet(command.set_name)) {
						std::cout << "Set " << command.set_name << " has been created\n";
				}
				else {
					std::cout << "Error: set " << command.set_name << " already exist\n";
				}
			}

			if (command.type == CommandType::INSERT) {
				Point point;
				
				point.x = command.x;
				point.y = command.y;
				
				if (!manager.hasSet(command.set_name)) {
					std::cout << "Error: set " << command.set_name << " doesn't exist\n";
					continue;
				}
				
				if (manager.insertPoint(command.set_name, point)) {
					std::cout << "Point inserted\n";
				}
				else {
					std::cout << "Point already exists\n";
				}
			}

			if (command.type == CommandType::CONTAINS) {
				Point point;
				point.x = command.x;
				point.y = command.y;
			
				if (!manager.hasSet(command.set_name)) {
					std::cout << "Error: set " << command.set_name << " doesn't exist\n";
					continue;
				}

				if (manager.containsPoint(command.set_name, point)) {
					std::cout << "TRUE\n";
				}
				else {
					std::cout << "FALSE\n";
				}
			}

			if (command.type == CommandType::PRINT_TREE) {
				if (!manager.printTree(command.set_name)) {
					std::cout << "Error: the tree of " << command.set_name << " doesn't exist\n";
				}
			}

			if (command.type == CommandType::SEARCH) {
				std::vector<Point> result;

				if (!manager.searchTree(command, result)) {
					std::cout << "Error: the tree of " << command.set_name << " doesn't exist\n";
				}
				else {
					for (const Point& point : result) {
						std::cout << "(" << point.x << ", " << point.y << ") ";
					}
					std::cout << "\n";
				}
			}
		}
		else {
			continue;
		}
	}
	return 0;
}
