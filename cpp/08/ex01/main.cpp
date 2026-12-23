#include "Span.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

static void basicTest() {
	Span sp(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
}

static void largeTest() {
	const long long count = 10000;
	Span sp(count);

	std::vector<int> values;
	values.reserve(count);

	std::srand(static_cast<long long>(std::time(0)));
	for (long long i = 0; i < count; ++i) {
		int value = std::rand();
		values.push_back(value);
	}

	sp.addRange(values.begin(), values.end());
	std::cout << "large shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "large longest: " << sp.longestSpan() << std::endl;
}

static void exceptionTests() {
	Span sp(1);
	sp.addNumber(42);
	try {
		sp.addNumber(84);
	} catch (const std::exception &e) {
		std::cout << "addNumber exception: " << e.what() << std::endl;
	}

	try {
		sp.shortestSpan();
	} catch (const std::exception &e) {
		std::cout << "shortestSpan exception: " << e.what() << std::endl;
	}
}

int main() {
	basicTest();
	largeTest();
	exceptionTests();
	return 0;
}
