#pragma once

#include "Types.h"
#include <string>
#include <vector>

// Реалізація KD-дерева: усі операції з вузлами знаходяться в KDTree.cpp.
class KDTree {
public:
	KDTree() = default;
	~KDTree();

	// Вузли володіють динамічною пам'яттю: копіювання дерева заборонене.
	KDTree(const KDTree&) = delete;
	KDTree& operator=(const KDTree&) = delete;

	bool insert(Point point);
	bool search(Point point);
	void print();
	void collect(std::vector<Point>& result);
	void searchInside(const Point& lowerLeft, const Point& upperRight, std::vector<Point>& result);
	void searchAbove(const BigInt& limit, std::vector<Point>& result);
	void searchNearest(const Point& target, std::vector<Point>& result);

private:
	struct Node;
	Node* root = nullptr;

	Node* insertRecursive(Node* node, Point point, int depth, bool& inserted);
	bool searchRecursive(Node* node, Point point, int depth);
	void printRecursive(Node* node, int depth, std::string prefix, bool isLast);
	void collectPoints(Node* node, std::vector<Point>& result);
	void insideRecursive(Node* node, const Point& lowerLeft, const Point& upperRight,
		int depth, std::vector<Point>& result);
	void aboveRecursive(Node* node, const BigInt& limit, int depth, std::vector<Point>& result);
	void nearestRecursive(Node* node, const Point& target, int depth,
		bool& found, BigInt& bestDistance, std::vector<Point>& result);
	void freeTree(Node* node);
};
