#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <list>

class PmergeMe {
public:
	PmergeMe();
	~PmergeMe();

	std::deque<int> sortDeque(const std::deque<int> &input) const;
	std::list<int> sortList(const std::list<int> &input) const;

private:
	struct Pair {
		int small;
		int large;
	};

	static bool pairLess(const Pair &x, const Pair &y);

	std::deque<std::size_t> buildJacobsthalOrder(std::size_t count) const;
	void insertBinaryDeque(std::deque<int> &chain, int value) const;
	void insertSortedList(std::list<int> &chain, int value) const;
};

#endif
