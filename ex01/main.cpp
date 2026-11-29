#include "span.hpp"
#include <iostream>
#include <random>
#include <time.h>

int main(void)
{
	srand(time(NULL));
	int N = 10000;
	try {
		Span test(N);
		test.addRandom(10000);
		std::cout << test.longestSpan() << std::endl;
		std::cout << test.shortestSpan() << std::endl;
		test.addNumber(0);
	}
	catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}
	try {
		Span ranger(N);
		ranger.addRange(0, 999, 400);
		std::cout << ranger << std::endl;
		std::cout << ranger.longestSpan() << std::endl;
		std::cout << ranger.shortestSpan() << std::endl;
	}
	catch (std::exception& e) {
		std::cout << e.what() << std::endl;
	}
}
