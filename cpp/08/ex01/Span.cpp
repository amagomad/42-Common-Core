#include "Span.hpp"

#include <cstdlib>
#include <limits>

Span::Span() : m_capacity(0), m_values() {}

Span::Span(unsigned int n) : m_capacity(n), m_values() {
	m_values.reserve(n);
}

Span::Span(const Span &other) : m_capacity(other.m_capacity), m_values(other.m_values) {}

Span &Span::operator=(const Span &other) {
	if (this == &other)
		return *this;
	m_capacity = other.m_capacity;
	m_values = other.m_values;
	return *this;
}

Span::~Span() {}

void Span::addNumber(int value) {
	if (m_values.size() >= m_capacity)
		throw SpanFullException();
	m_values.push_back(value);
}

long long Span::shortestSpan() const {
	if (m_values.size() < 2)
		throw NotEnoughElementsException();

	std::vector<int> sorted(m_values);
	std::sort(sorted.begin(), sorted.end());

	long long minSpan = static_cast<long long>(std::abs(sorted[1] - sorted[0]));
	for (std::size_t i = 2; i < sorted.size(); ++i) {
		long long span = static_cast<long long>(std::abs(sorted[i] - sorted[i - 1]));
		if (span < minSpan)
			minSpan = span;
	}
	return minSpan;
}

long long Span::longestSpan() const {
	if (m_values.size() < 2)
		throw NotEnoughElementsException();

	long long minVal = *std::min_element(m_values.begin(), m_values.end());
	long long maxVal = *std::max_element(m_values.begin(), m_values.end());
	return static_cast<long long>(maxVal - minVal);
}

const char *Span::SpanFullException::what() const throw() {
	return "Span is full";
}

const char *Span::NotEnoughElementsException::what() const throw() {
	return "Not enough elements to compute span";
}
