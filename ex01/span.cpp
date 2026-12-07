#include <cmath>
#include <climits>
#include "span.hpp"
#include <iostream>
#include <algorithm>

void	Span::addNumber(int n) {
	if (_numbers.size() == _maxSize)
		throw (std::overflow_error("Maximum size reached."));
	_numbers.push_back(n);
}

unsigned int		Span::shortestSpan() const {
	if (_numbers.size() < 2)
		throw (std::logic_error("Cannot have span if size is smaller than 2 (two)."));
	std::vector<int> copy = _numbers;
	std::sort(copy.begin(), copy.end());

	unsigned int min_span = UINT_MAX;
	std::vector<int>::const_iterator it;
	for (it = copy.begin() + 1; it != copy.end(); it++) {
		unsigned int step = static_cast<unsigned int>(*it) - static_cast<unsigned int>(*(it - 1));
		if (step < min_span)
			min_span = step;
	}

	return (min_span);
}

unsigned int		Span::longestSpan() const {
	if (_numbers.size() < 2)
		throw (std::logic_error("Cannot have span if size is smaller than 2 (two)."));
	int max = *std::max_element(_numbers.begin(), _numbers.end());
	int min = *std::min_element(_numbers.begin(), _numbers.end());
	return (static_cast<unsigned int>(max) - static_cast<unsigned int>(min));
}

void	Span::addRange(int start, int end, size_t amount) {
	if (amount == 0)
		throw (std::logic_error("Divide by zero"));
	float stepsize = static_cast<float>(abs(end-start)) / amount;

	// Just wanted to use the ternary operator for once.
	// I am aware a simple if statement is better
	stepsize = (start > end) ? -stepsize : stepsize ;
	for (size_t i = 0; i < amount; i++)
		addNumber(start + static_cast<int>((i * stepsize)));
}

void Span::addRandom(unsigned int amount, unsigned int max) {
	for (size_t i = 0; i < amount; i ++)
		addNumber(rand()%max);
}

void	Span::addRandom(unsigned int amount)
{
	for (size_t i = 0; i < amount; i ++)
		addNumber(rand());
}

Span::Span(unsigned int n) : _maxSize(n) {};

Span&	Span::operator=(const Span& other) {
	if (this != &other)
	{
		this->_numbers = other._numbers;
		this->_maxSize = other._maxSize;
	}
	return (*this);
};

int	Span::getAtIndex(size_t i) const {
	if (i >= _numbers.size())
		throw (std::overflow_error("Out of Index"));
	return (_numbers[i]);
}

size_t Span::getSize() const {
	return _numbers.size();
}

Span::Span(const Span& other){
	*this = other;
}

Span::~Span() {};

std::ostream&	operator<<(std::ostream& o, const Span& ref) {
	for (size_t i = 0; i < ref.getSize(); i++) {
		std::cout << ref.getAtIndex(i) << std::endl;
	}
	return (o);
}

