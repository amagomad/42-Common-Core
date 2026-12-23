#include "PmergeMe.hpp"

#include <algorithm>
#include <cstdlib>

PmergeMe::PmergeMe() {}
PmergeMe::~PmergeMe() {}

bool PmergeMe::pairLess(const Pair &x, const Pair &y) {
	return x.large < y.large;
}

std::deque<std::size_t> PmergeMe::buildJacobsthalOrder(std::size_t count) const {
	std::deque<std::size_t> order;
	if (count == 0)
		return order;
	order.push_back(1);
	if (count == 1)
		return order;

	std::size_t j0 = 0;
	std::size_t j1 = 1;
	std::size_t j2 = 1;
	while (j2 < count) {
		for (std::size_t i = j2; i > j1; --i)
			order.push_back(i);
		j0 = j1;
		j1 = j2;
		j2 = j1 + 2 * j0;
	}
	for (std::size_t i = count; i > j1; --i)
		order.push_back(i);

	return order;
}

void PmergeMe::insertBinaryDeque(std::deque<int> &chain, int value) const {
	std::size_t left = 0;
	std::size_t right = chain.size();
	while (left < right) {
		std::size_t mid = left + (right - left) / 2;
		if (value < chain[mid])
			right = mid;
		else
			left = mid + 1;
	}
	chain.insert(chain.begin() + static_cast<std::deque<int>::difference_type>(left), value);
}

void PmergeMe::insertSortedList(std::list<int> &chain, int value) const {
	std::list<int>::iterator it = chain.begin();
	while (it != chain.end() && *it <= value)
		++it;
	chain.insert(it, value);
}

std::deque<int> PmergeMe::sortDeque(const std::deque<int> &input) const {
	if (input.size() < 2)
		return input;

	std::deque<Pair> pairs;
	int stray = 0;
	bool hasStray = (input.size() % 2 != 0);
	std::size_t limit = input.size() - (hasStray ? 1 : 0);

	for (std::size_t i = 0; i < limit; i += 2) {
		int a = input[i];
		int b = input[i + 1];
		Pair p;
		if (a < b) {
			p.small = a;
			p.large = b;
		} else {
			p.small = b;
			p.large = a;
		}
		pairs.push_back(p);
	}

	if (hasStray)
		stray = input.back();

	std::sort(pairs.begin(), pairs.end(), PmergeMe::pairLess);

	std::deque<int> chain;
	std::deque<int> pend;
	for (std::size_t i = 0; i < pairs.size(); ++i) {
		chain.push_back(pairs[i].large);
		pend.push_back(pairs[i].small);
	}

	if (hasStray)
		pend.push_back(stray);

	std::deque<std::size_t> order = buildJacobsthalOrder(pend.size());
	for (std::size_t i = 0; i < order.size(); ++i) {
		std::size_t idx = order[i] - 1;
		if (idx < pend.size())
			insertBinaryDeque(chain, pend[idx]);
	}

	return chain;
}

std::list<int> PmergeMe::sortList(const std::list<int> &input) const {
	if (input.size() < 2)
		return input;

	std::list<Pair> pairs;
	int stray = 0;
	bool hasStray = (input.size() % 2 != 0);

	std::list<int>::const_iterator it = input.begin();
	while (it != input.end()) {
		int a = *it;
		++it;
		if (it == input.end()) {
			stray = a;
			break;
		}
		int b = *it;
		++it;
		Pair p;
		if (a < b) {
			p.small = a;
			p.large = b;
		} else {
			p.small = b;
			p.large = a;
		}
		pairs.push_back(p);
	}

	pairs.sort(PmergeMe::pairLess);

	std::list<int> chain;
	std::list<int> pend;
	for (std::list<Pair>::const_iterator pit = pairs.begin(); pit != pairs.end(); ++pit) {
		chain.push_back(pit->large);
		pend.push_back(pit->small);
	}

	if (hasStray)
		pend.push_back(stray);

	std::deque<std::size_t> order = buildJacobsthalOrder(pend.size());
	for (std::size_t i = 0; i < order.size(); ++i) {
		std::size_t idx = order[i] - 1;
		if (idx < pend.size()) {
			std::list<int>::const_iterator pit = pend.begin();
			for (std::size_t j = 0; j < idx; ++j)
				++pit;
			insertSortedList(chain, *pit);
		}
	}

	return chain;
}
