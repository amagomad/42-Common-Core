#include "PmergeMe.hpp"

#include <climits>
#include <ctime>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <list>

static bool parsePositiveInt(const char *s, int &out) {
	if (!s || *s == '\0')
		return false;
	for (const char *p = s; *p; ++p) {
		if (*p < '0' || *p > '9')
			return false;
	}
	char *end = 0;
	long value = std::strtol(s, &end, 10);
	if (*end != '\0')
		return false;
	if (value <= 0 || value > INT_MAX)
		return false;
	out = static_cast<int>(value);
	return true;
}

static void printSequence(const std::string &label, const std::deque<int> &seq) {
	std::cout << label;
	for (std::size_t i = 0; i < seq.size(); ++i) {
		if (i)
			std::cout << " ";
		std::cout << seq[i];
	}
	std::cout << std::endl;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		std::cerr << "Error" << std::endl;
		return 1;
	}

	std::deque<int> inputDeque;
	std::list<int> inputList;

	for (int i = 1; i < argc; ++i) {
		int value = 0;
		if (!parsePositiveInt(argv[i], value)) {
			std::cerr << "Error" << std::endl;
			return 1;
		}
		inputDeque.push_back(value);
		inputList.push_back(value);
	}

	PmergeMe sorter;

	printSequence("Before: ", inputDeque);

	std::clock_t startDeque = std::clock();
	std::deque<int> sortedDeque = sorter.sortDeque(inputDeque);
	std::clock_t endDeque = std::clock();

	std::clock_t startList = std::clock();
	std::list<int> sortedList = sorter.sortList(inputList);
	std::clock_t endList = std::clock();

	printSequence("After: ", sortedDeque);

	double dequeTime = static_cast<double>(endDeque - startDeque) * 1000000.0 / CLOCKS_PER_SEC;
	double listTime = static_cast<double>(endList - startList) * 1000000.0 / CLOCKS_PER_SEC;

	std::cout << "Time to process a range of " << inputDeque.size()
			  << " elements with std::deque : " << dequeTime << " us" << std::endl;
	std::cout << "Time to process a range of " << inputDeque.size()
			  << " elements with std::list : " << listTime << " us" << std::endl;

	(void)sortedList;
	return 0;
}
