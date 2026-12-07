#pragma once
#include <stack>
#include <deque>

/*
 * std::stack is really a std::deque (or could technically als be vector orsmth)
 * so std::stack is wrapper that restricts certain usage of the underlying container.
 *
 * We can access this container using the this->c;
 * Then we can access other elements from the stack.
 *
 * So the idea is to add these iterators that can 
 * return to the element in the stack (?)
 *
 * Technically, using std::deque is "wrong" and you need to specify which container
 * you are using by calling the std::stack::container_type(::iterator)
 * I don't think it is wrong if you know that by default, std::stack wraps around
 * std::deque. It is BETTER to use the container, but not wrong (I would say)
 * but so technically, this also works:
 * typedef typename std::deque<T>::iterator	iterator;
 */
template<typename T>
class MutantStack : public std::stack<T> {
	public :
		MutantStack() {};
		~MutantStack() {};
		// note that we don't have to redefine
		// what kind of MutantStack we want to have
		// (as in, what template it will use.
		MutantStack(const MutantStack& other) {*this = other;};
		MutantStack&	operator=(const MutantStack& other) {
			if (this != &other) {
				// Here, I believe we do need to very
				// specifically state we want the
				// assignment operator from the std::stack<T>
				// because `this` now also has its unique
				// assignment operator.
				std::stack<T>::operator=(other);
			}
			return (*this);
		}
		// typedef allows us to write `iterator` instead of
		// std::deque<T>::iterator. So it is just writing an
		// alias. 		
		typedef typename std::stack<T>::container_type::iterator iterator;
		// typename in this context, is used to work with the
		// iterator even though the template T has not been 
		// defined yet.
		typedef typename std::stack<T>::container_type::const_iterator const_iterator;

		typedef typename std::stack<T>::container_type::reverse_iterator reverse_iterator;
		typedef typename std::stack<T>::container_type::const_reverse_iterator const_reverse_iterator;
		// You need to use `this` in order for the compiler
		// to understand where the container `c` is defined.
		iterator begin() {
			return (this->c.begin());
		}
		// The other approach: 
		// Container is protected and inherited from whatever
		// std::stack is wrapping around (std::deque by default)
		// Thus `c` is not defined in the first layer. By 
		// specifying the base class, you can clarify for the 
		// compiler where this `c` container is declared.
		iterator end() {
			return (std::stack<T>::c.end());
		}
		const_iterator begin() const {
			return (this->c.begin());
		}
		const_iterator end() const {
			return (this->c.end());
		}
		reverse_iterator rbegin() {
			return (this->c.rbegin());
		}
		reverse_iterator rend() {
			return (this->c.rend());
		}
		const_reverse_iterator rbegin() const {
			return (this->c.rbegin());
		}
		const_reverse_iterator rend() const {
			return (this->c.rend());
		}

};
