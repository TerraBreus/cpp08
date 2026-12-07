#include "span.hpp"
#include <limits.h>
#include <iostream>
#include <random>
#include <time.h>

void printSpan(Span& s) {
	std::cout << "\033[033mPrinting Entire Span:\033[0m" << std::endl;
	std::cout << s;
	std::cout << "\033[033mEnd of Span\033[0m" << std::endl;
}

void	trySpan(int N, unsigned int max)
{
	std::cout << "\033[032mTestingSpanRang" << std::endl;
	std::cout << "\033[038m";
	std::cout << "Span with size (N): " << std::to_string(N) << "\n";
	std::cout << "addRandom() will range from 0 to " + std::to_string(max);
	std::cout << "\033[0m" << std::endl;
	Span s(N);
	try {
		s.addRandom(N, max);
		std::cout << "\033[035mLongest Span: \033[0m";
		std::cout << s.longestSpan() << std::endl;
		std::cout << "\033[035mShortest Span: \033[0m";
		std::cout << s.shortestSpan() << std::endl;
	}
	catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}
	printSpan(s);
}

void	trySpanRange(int N, int start, int end, int amount) {
	std::cout << "\033[032mTestingSpanRang" << std::endl;
	std::cout << "\033[038m";
	std::cout << "Span with size (N): " << std::to_string(N) << "\n";
	std::cout << "Range will start from " << std::to_string(start);
	std::cout << " to " << std::to_string(end) << "\n";
	std::cout << "Range will add " + std::to_string(amount) + " amount of entries";
	std::cout << "\033[0m" << std::endl;
	Span ranger(N);
	try {
		ranger.addRange(start, end, amount);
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
	trySpan(10, 20);
	trySpan(1, 2);
	trySpanRange(10, 0, 12, 15);
	trySpan(0, 20);
	trySpanRange(10, 0, 12, 1500);
	std::cout << "\033[032mDefault Constructor";
	std::cout << "\033[038m" << std::endl;
	Span s;
	try {
		s.addRandom(1);
	}
	catch (std::exception& e) {
		std::cout << "\033[031mERROR: \033[0m";
		std::cout << e.what() << std::endl;
	}
	Span a(12);
	a.addRandom(12, 44);
	Span b(a);
	printSpan(b);
	try {
		b.addRange(0, 12, 0);
	}
	catch (std::exception& e) {
		std::cout << "\033[031mERROR: \033[0m";
		std::cout << e.what() << std::endl;
	}
	Span ht(3);
	ht.addNumber(INT_MAX);
	ht.addNumber(INT_MIN);
	try {
		std::cout << "\033[035mLongest Span: \033[0m";
		std::cout << ht.longestSpan() << std::endl;
		std::cout << "\033[035mShortest Span: \033[0m";
		std::cout << ht.shortestSpan() << std::endl;
	}
	catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}
	// Change this if you want to do more
	int hier = INT_MAX / 1000;
	Span nw(hier);
	nw.addRandom(hier);
	try {
		std::cout << "bomba numbers because subject is a tiny weeny annoying ant lover" << std::endl;
		std::cout << nw.longestSpan() << std::endl;
		std::cout << nw.shortestSpan() << std::endl;
		nw.addRandom(1);
	}
	catch (std::exception& e) {
		std::cout << "\033[031mERROR: \033[0m";
		std::cout << e.what() << std::endl;
	}
}
