#include "easyfind.hpp"
#include <vector>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <deque>
#include <list>

/*
 * Associative containers do not need to be handled!
 *
 * Associative: meaning entries are associated with something. (key, value)
 * Most common examples are std::pair, std::map, std::unorder_map
*/

template <typename T>
void	test_case(std::string scene, T& container, int to_find)
{
	std::cout << "\033[32m" << scene << "\033[0m" << std::endl;
	try {
		typename T::iterator it = easyfind(container, to_find);
		std::cout << "Found: " << *it << std::endl;
		while (++it != container.end())
			std::cout << " " << *it;
		std::cout << std::endl;
	}
	catch (const easyfind_exception<int>& e) {
		std::cerr << e.what() << std::endl;
		std::cerr << "Additional info: " << e.what_data() << std::endl;
	}
}

template <typename T>
void	push_random(T& container, int n)
{
	static int start = 0;
	if (start == 0) {
		srand(time(NULL));
		start = 1;
	}
	for (int i = 0; i < n; i++) {
		container.push_back(rand());
	}
}

template <typename T>
void	push_range(T& container, int start, int end)
{
	if (end < start) 
		std::swap(start, end);
	for (int i = 0; i < end - start; i++)
		container.push_back(start + i);
}

template <typename T>
void	range_of_tests(std::string type, T& victor) {
	std::cout << "\033[31m" << "Testing with container: " << type << "\033[0m" << std::endl;
	push_random(victor, 12);
	test_case("Scene 1: Search for 5 in container with random integers.", victor, 5);
	victor.clear();
	push_range(victor, 1, 15);
	test_case("Scene2: Search for 4, in container with range from 1 to 15.", victor, 4);
	victor.clear();
	test_case("Scene3: Searching in empty container.", victor, 12);
	push_range(victor, 0, 5);
	push_range(victor, 0, 5);
	test_case("Scene 4: Searching in container with duplicates", victor, 2);
}

template <typename T>
void	const_test_case(std::string scene, const T& container, int to_find)
{
	std::cout << "\033[32m" << scene << "\033[0m" << std::endl;
	try {
		typename T::const_iterator it = easyfind(container, to_find);
		std::cout << "Found: " << *it << std::endl;
		while (++it != container.end())
			std::cout << " " << *it;
		std::cout << std::endl;
	}
	catch (const easyfind_exception<int>& e) {
		std::cerr << e.what() << std::endl;
		std::cerr << "Additional info: " << e.what_data() << std::endl;
	}
}

template <typename T>
void	const_test(std::string type, const T& cont) {
	std::cout << "\033[31m" << "Testing with const container: " << type << "\033[0m" << std::endl;
	const_test_case("Scene: constant container. Searching for nr 2", cont, 2);
	const_test_case("Scene: constant container. Searching for nr 12", cont, 12);
}

int main(void)
{
	std::vector<int> victor;
	range_of_tests("vector", victor);
	std::deque<int> deq;
	range_of_tests("deque", deq);
	std::list<int> lis;
	range_of_tests("list", lis);
	const std::vector<int> c_victor{1, 2, 3, 4, 5};
	const_test("vector", c_victor);
	const std::deque<int> c_deq{1,2,3,4,5,66,5,4};
	const_test("deque", c_deq);
}
