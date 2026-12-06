#pragma once
#include <stack>

/*
 * std::stack is really a std::deque (or could technically als be vector orsmth)
 * so std::stack is wrapper that restricts certain usage of the underlying container.
 *
 * We can access this container using the this->c;
 * Then we can access other elements from the stack.
 *
 * So the idea is to add these iterators that can 
 * return to the element in the stack (?)
 */
template<typename T>
class MutantStack : public std::stack<T> {
	public :
		MutantStack() {};
		~MutantStack() {};
		// note that we don't have to redefine
		// what kind of MutantStack we want to have
		// (as in, what template it will use.
		MutantStack(MutantStack& other) {*this = other;};
		MutantStack&	operator=(MutantStack& other) {
			if (this != &other) {
				std::stack<T>::operator=(other);
			}
			return (*this);
		}
};
