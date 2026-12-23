#include "iter.hpp"
#include <iostream>
#include <string>

static void printInt(const int &value) {
	std::cout << value << " ";
}

static void incrementInt(int &value) {
	value += 1;
}

static void printString(const std::string &value) {
	std::cout << value << " ";
}

int main() {
	int numbers[] = {1, 2, 3, 4, 5};
	std::size_t nlen = sizeof(numbers) / sizeof(numbers[0]);

	iter(numbers, nlen, &printInt);
	std::cout << std::endl;

	iter(numbers, nlen, &incrementInt);
	iter(numbers, nlen, &printInt);
	std::cout << std::endl;

	const std::string words[] = {"hello", "iter", "template"};
	std::size_t wlen = sizeof(words) / sizeof(words[0]);

	iter(words, wlen, &printString);
	std::cout << std::endl;

	return 0;
}
