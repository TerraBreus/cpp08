#include "MutantStack.hpp"
#include <iostream>
#include <list>
#include <string>

static void printTitle(const std::string &title)
{
	std::cout << "\n== " << title << " ==" << std::endl;
}

static void subjectTest()
{
	printTitle("subject test");
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << "top: " << mstack.top() << std::endl;
	mstack.pop();
	std::cout << "size: " << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
	std::cout << "copied std::stack size: " << s.size() << std::endl;
}

static void listComparison()
{
	printTitle("same sequence with std::list");
	MutantStack<int> mstack;
	std::list<int> lst;
	mstack.push(5);
	mstack.push(17);
	mstack.pop();
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	lst.push_back(5);
	lst.push_back(17);
	lst.pop_back();
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	lst.push_back(0);
	std::cout << "MutantStack:";
	for (MutantStack<int>::iterator it = mstack.begin(); it != mstack.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
	std::cout << "std::list:  ";
	for (std::list<int>::iterator it = lst.begin(); it != lst.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
}

static void basicBehavior()
{
	printTitle("basic stack behavior");
	MutantStack<int> ms;
	std::cout << "empty on new: " << ms.empty() << std::endl;
	ms.push(42);
	std::cout << "empty after push: " << ms.empty() << std::endl;
	std::cout << "top: " << ms.top() << std::endl;
	std::cout << "size: " << ms.size() << std::endl;
	ms.pop();
	std::cout << "empty after pop: " << ms.empty() << std::endl;
	std::cout << "size after pop: " << ms.size() << std::endl;

	MutantStack<int> one;
	one.push(7);
	std::cout << "single element iteration:";
	for (MutantStack<int>::iterator it = one.begin(); it != one.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
}

static void iteratorBehavior()
{
	printTitle("iterator behavior");
	MutantStack<int> ms;
	std::cout << "begin == end on empty: " << (ms.begin() == ms.end()) << std::endl;
	ms.push(10);
	ms.push(20);
	ms.push(30);

	MutantStack<int>::iterator it = ms.begin();
	std::cout << "first: " << *it << std::endl;
	++it;
	std::cout << "after ++: " << *it << std::endl;
	--it;
	std::cout << "after --: " << *it << std::endl;

	for (MutantStack<int>::iterator i = ms.begin(); i != ms.end(); ++i)
		*i += 1;
	std::cout << "after incrementing through iterators:";
	for (MutantStack<int>::iterator i = ms.begin(); i != ms.end(); ++i)
		std::cout << " " << *i;
	std::cout << std::endl;
	std::cout << "top now: " << ms.top() << std::endl;

	std::cout << "second pass:";
	for (MutantStack<int>::iterator i = ms.begin(); i != ms.end(); ++i)
		std::cout << " " << *i;
	std::cout << std::endl;
}

static void constIteratorBehavior()
{
	printTitle("const iterator behavior");
	MutantStack<int> ms;
	ms.push(1);
	ms.push(2);
	ms.push(3);
	const MutantStack<int> &cref = ms;
	std::cout << "const iteration:";
	for (MutantStack<int>::const_iterator it = cref.begin(); it != cref.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
	std::cout << "const begin == end on empty: " << (MutantStack<int>().begin() == MutantStack<int>().end()) << std::endl;
}

static void reverseIteratorBehavior()
{
	printTitle("reverse iterator behavior");
	MutantStack<int> ms;
	ms.push(1);
	ms.push(2);
	ms.push(3);
	std::cout << "reverse (top-to-bottom):";
	for (MutantStack<int>::reverse_iterator it = ms.rbegin(); it != ms.rend(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;

	const MutantStack<int> &cref = ms;
	std::cout << "const reverse:";
	for (MutantStack<int>::const_reverse_iterator it = cref.rbegin(); it != cref.rend(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
}

static void copyAndAssignment()
{
	printTitle("copy / assignment deep copy");
	MutantStack<int> original;
	original.push(1);
	original.push(2);
	original.push(3);

	MutantStack<int> copy(original);
	copy.push(99);
	std::cout << "original top after mutating copy: " << original.top() << std::endl;
	std::cout << "copy top: " << copy.top() << std::endl;
	std::cout << "original size: " << original.size() << std::endl;
	std::cout << "copy size: " << copy.size() << std::endl;

	MutantStack<int> assigned;
	assigned.push(777);
	assigned = original;
	original.pop();
	std::cout << "original top after pop: " << original.top() << std::endl;
	std::cout << "assigned top (should be unchanged): " << assigned.top() << std::endl;
	std::cout << "assigned size: " << assigned.size() << std::endl;

	MutantStack<int> self(original);
	MutantStack<int> &selfRef = self;
	self = selfRef;
	std::cout << "self-assign top: " << self.top() << std::endl;
	std::cout << "self-assign size: " << self.size() << std::endl;

	MutantStack<int> empty;
	MutantStack<int> emptyCopy(empty);
	MutantStack<int> emptyAssigned;
	emptyAssigned = empty;
	std::cout << "empty copy size: " << emptyCopy.size() << std::endl;
	std::cout << "empty assigned size: " << emptyAssigned.size() << std::endl;

	MutantStack<int> a;
	MutantStack<int> b;
	MutantStack<int> c;
	a.push(10);
	b.push(20);
	c.push(30);
	a = b = c;
	std::cout << "chained assignment a top/size: " << a.top() << "/" << a.size() << std::endl;
	std::cout << "chained assignment b top/size: " << b.top() << "/" << b.size() << std::endl;
}

static void differentTypesAndLarge()
{
	printTitle("different type / larger set / interleaved");
	MutantStack<std::string> words;
	words.push("hello");
	words.push("mutant");
	words.push("stack");
	std::cout << "string top: " << words.top() << std::endl;
	std::cout << "string contents:";
	for (MutantStack<std::string>::iterator it = words.begin(); it != words.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;

	MutantStack<int> big;
	for (int i = 0; i < 100; ++i)
		big.push(i);
	int sum = 0;
	for (MutantStack<int>::iterator it = big.begin(); it != big.end(); ++it)
		sum += *it;
	std::cout << "sum of 0..99: " << sum << std::endl;
	std::cout << "big size: " << big.size() << std::endl;

	MutantStack<int> interleaved;
	interleaved.push(1);
	interleaved.push(2);
	interleaved.push(3);
	interleaved.pop();
	interleaved.push(4);
	std::cout << "interleaved contents:";
	for (MutantStack<int>::iterator it = interleaved.begin(); it != interleaved.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;
}

int main()
{
	subjectTest();
	listComparison();
	basicBehavior();
	iteratorBehavior();
	constIteratorBehavior();
	reverseIteratorBehavior();
	copyAndAssignment();
	differentTypesAndLarge();
	return 0;
}
