#pragma once

#include <vector>
#include <stdexcept>

class Span {
private:
    std::vector<int> _numbers;
    unsigned int     _maxSize;

public:
    Span(unsigned int n = 0);
    Span(const Span& other);
    Span& operator=(const Span& other);
    ~Span();

    void addNumber(int n);
	void addRange(int start, int end, size_t amount);
	void addRandom(unsigned int amount);
	void addRandom(unsigned int amount, unsigned int max);
    unsigned int shortestSpan() const;
    unsigned int longestSpan() const;

	int getAtIndex(size_t i) const;
	size_t getSize() const;

};


std::ostream&	operator<<(std::ostream& o, const Span& ref);
/*
 * Longest span is just the max - min
 *
 * Shortest span: 
 * - sort the array (in a copy)
 * - check the smallest difference between all steps
 *
 * Pitfalls
 * 	MaxSize reached
 * 	Not enough numbers for Span (<2)
*/
