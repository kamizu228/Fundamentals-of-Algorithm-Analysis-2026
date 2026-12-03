#include "KDTree.h"
#include <iostream>

struct KDTree::Node {
    Point point;
    Node* left = nullptr;
    Node* right = nullptr;
};

KDTree::Node* KDTree::insertRecursive(Node* node, Point point, int depth, bool& inserted) {
	if (node == nullptr) {
		inserted = true;
		return new Node{ point };
	}

	if (point.x == node->point.x && point.y == node->point.y) {
		inserted = false;
		return node;
	}

	// Calculate current dimension (cd)
	int cd = depth % 2;

	if (cd == 0) { // якщо Х
		if (point.x < node->point.x) {
			node->left = insertRecursive(node->left, point, depth + 1, inserted);
		}
		else {
			node->right = insertRecursive(node->right, point, depth + 1, inserted);
		}
	}
	else { // якщо Y
		if (point.y < node->point.y) {
			node->left = insertRecursive(node->left, point, depth + 1, inserted);
		}
		else {
			node->right = insertRecursive(node->right, point, depth + 1, inserted);
		}
	}
	return node;

}

bool KDTree::searchRecursive(Node* node, Point point, int depth) {
	if (node == nullptr) return false;
	if (node->point.x == point.x && node->point.y == point.y) return true;

	int cd = depth % 2;

	if (cd == 0) {
		if (point.x < node->point.x) {
			return searchRecursive(node->left, point, depth + 1);
		}
		else {
			return searchRecursive(node->right, point, depth + 1);
		}
	}
	else {
		if (point.y < node->point.y) {
			return searchRecursive(node->left, point, depth + 1);
		}
		else {
			return searchRecursive(node->right, point, depth + 1);
		}
	}
}

void KDTree::printRecursive(Node* node, int depth, std::string prefix, bool isLast) {
	if (node == nullptr) return;

	// Те, що стоїть перед гілкою
	std::cout << prefix;

	if (isLast) std::cout << "└── ";
	else std::cout << "├── ";


	char axis = (depth % 2 == 0) ? 'X' : 'Y';

	std::cout << "(" << node->point.x << ", " << node->point.y << ")" << "[" << axis << "]\n";

	// Префікс для дітей цього вузла
	std::string childPrefix = prefix;

	if (isLast) childPrefix += "    ";
	else childPrefix += "│   ";

	// Якщо є обидві дитини:
	if (node->left != nullptr && node->right != nullptr) {
		printRecursive(node->left, depth + 1, childPrefix, false);
		printRecursive(node->right, depth + 1, childPrefix, true);	
	}

	// Якщо є одна дитина left:
	else if (node->left != nullptr){
		printRecursive(node->left, depth + 1, childPrefix, true);
	}
	else if (node->right != nullptr) {
		printRecursive(node->right, depth + 1, childPrefix, true);

	}
}

void KDTree::collectPoints(Node* node, std::vector<Point>& result) {
	if (node == nullptr) return;

	result.push_back(node->point);

	collectPoints(node->left, result);
	collectPoints(node->right, result);
}

void KDTree::insideRecursive(Node* node, const Point& lowerLeft, const Point& upperRight,
	int depth, std::vector<Point>& result) {
	if (node == nullptr) return;

	if (lowerLeft.x <= node->point.x && node->point.x <= upperRight.x &&
		lowerLeft.y <= node->point.y && node->point.y <= upperRight.y) {
		result.push_back(node->point);
	}

	if (depth % 2 == 0) { // поділ по X
		if (lowerLeft.x < node->point.x)
			insideRecursive(node->left, lowerLeft, upperRight, depth + 1, result);
		if (upperRight.x >= node->point.x)
			insideRecursive(node->right, lowerLeft, upperRight, depth + 1, result);
	}
	else { // поділ по Y
		if (lowerLeft.y < node->point.y)
			insideRecursive(node->left, lowerLeft, upperRight, depth + 1, result);
		if (upperRight.y >= node->point.y)
			insideRecursive(node->right, lowerLeft, upperRight, depth + 1, result);
	}
}

void KDTree::aboveRecursive(Node* node, const BigInt& limit, int depth, std::vector<Point>& result) {
	if (node == nullptr) return;

	if (node->point.y > limit) result.push_back(node->point);

	if (depth % 2 == 0) { // поділ по X нічого не говорить про Y
		aboveRecursive(node->left, limit, depth + 1, result);
		aboveRecursive(node->right, limit, depth + 1, result);
	}
	else if (node->point.y > limit) {
		aboveRecursive(node->left, limit, depth + 1, result);
		// Усе праве піддерево має y >= node->point.y > limit.
		collectPoints(node->right, result);
	}
	else {
		// У лівому піддереві всі y < node->point.y <= limit.
		aboveRecursive(node->right, limit, depth + 1, result);
	}
}

void KDTree::nearestRecursive(Node* node, const Point& target, int depth,
	bool& found, BigInt& bestDistance, std::vector<Point>& result) {
	if (node == nullptr) return;

	const BigInt dx = node->point.x - target.x;
	const BigInt dy = node->point.y - target.y;
	const BigInt distance = dx * dx + dy * dy;

	if (!found || distance < bestDistance) {
		found = true;
		bestDistance = distance;
		result.clear();
		result.push_back(node->point);
	}
	else if (distance == bestDistance) {
		result.push_back(node->point);
	}

	const BigInt splitDelta = (depth % 2 == 0) ? target.x - node->point.x : target.y - node->point.y;
	Node* nearBranch = (splitDelta < 0) ? node->left : node->right;
	Node* farBranch = (splitDelta < 0) ? node->right : node->left;

	nearestRecursive(nearBranch, target, depth + 1, found, bestDistance, result);
	// Друга гілка може мати точку не далі за поточний мінімум.
	// Важливо <=, щоб не втратити сусідів з ОДНАКОВОЮ відстанню.
	if (splitDelta * splitDelta <= bestDistance) {
		nearestRecursive(farBranch, target, depth + 1, found, bestDistance, result);
	}
}

void KDTree::freeTree(Node* node) {
	if (!node) return;
	freeTree(node->left);
	freeTree(node->right);
	delete node;
}

KDTree::~KDTree() {
	freeTree(root); // коли обєкт дерево знищується, чистимо память
}

bool KDTree::insert(Point point) {
	bool inserted = false;
	root = insertRecursive(root, point, 0, inserted);
	return inserted;
}

bool KDTree::search(Point point) {
	return searchRecursive(root, point, 0);
}

void KDTree::print() {
	if (root == nullptr) {
		std::cout << "Tree is empty\n";
		return;
	}

	std::cout << "(" << root->point.x << ", " << root->point.y << ")\n";

	if (root->left != nullptr && root->right != nullptr) {
		printRecursive(root->left, 1, "", false);
		printRecursive(root->right, 1, "", true);
	}
	else if (root->left != nullptr) {
		printRecursive(root->left, 1, "", true);
	}
	else if (root->right != nullptr) {
		printRecursive(root->right, 1, "", true);
	}
}

void KDTree::collect(std::vector<Point>& result) {
	collectPoints(root, result);
}

void KDTree::searchInside(const Point& lowerLeft, const Point& upperRight, std::vector<Point>& result) {
	insideRecursive(root, lowerLeft, upperRight, 0, result);
}

void KDTree::searchAbove(const BigInt& limit, std::vector<Point>& result) {
	aboveRecursive(root, limit, 0, result);
}

void KDTree::searchNearest(const Point& target, std::vector<Point>& result) {
	bool found = false;
	BigInt bestDistance = 0;
	nearestRecursive(root, target, 0, found, bestDistance, result);
}
