#include "span.hpp"
#include <iostream>
#include <random>
#include <time.h>

void	trySpan(Span& s)
{
	try {
		std::cout << "\033[035mLongest Span: \033[0m";
		std::cout << s.longestSpan() << std::endl;
		std::cout << "\033[035mShortest Span: \033[0m";
		std::cout << s.shortestSpan() << std::endl;
	}
	catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}
}

void printSpan(Span& s) {
	std::cout << "\033[033mPrinting Entire Span:\033[0m" << std::endl;
	std::cout << s;
	std::cout << "\033[033mEnd of Span\033[0m" << std::endl;
}

void	trySpanRange() {
	Span ranger(12);
	try {
		ranger.addRange(0, 999, 400);
		std::cout << ranger << std::endl;
		std::cout << ranger.longestSpan() << std::endl;
		std::cout << ranger.shortestSpan() << std::endl;
	}
	catch (std::exception& e) {
		std::cout << "\033[031mERROR: \033[0m";
		std::cout << e.what() << std::endl;
	}
	printSpan(ranger);
}

int main(void)
{
	srand(time(NULL));
	int N = 10;
	Span s(N);
	s.addRandom(N, 20);
	trySpan(s);
	printSpan(s);
	trySpanRange();
}
