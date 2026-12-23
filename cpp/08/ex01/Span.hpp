#ifndef SPAN_HPP
#define SPAN_HPP

#include <algorithm>
#include <exception>
#include <vector>

class Span {
public:
	Span(unsigned int n);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void addNumber(int value);

	template <typename InputIt>
	void addRange(InputIt first, InputIt last) {
		unsigned int count = 0;
		for (InputIt it = first; it != last; ++it)
			++count;
		if (m_values.size() + count > m_capacity)
			throw SpanFullException();
		for (InputIt it = first; it != last; ++it)
			m_values.push_back(*it);
	}

	long long shortestSpan() const;
	long long longestSpan() const;

	class SpanFullException : public std::exception {
	public:
		virtual const char *what() const throw();
	};

	class NotEnoughElementsException : public std::exception {
	public:
		virtual const char *what() const throw();
	};

private:
	Span();

	unsigned int m_capacity;
	std::vector<int> m_values;
};

#endif
