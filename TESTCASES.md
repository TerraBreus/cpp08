# CPP08 Test Cases (ex00-ex02)

Use these as a checklist when writing your own `main.cpp` tests. Cases marked **[blocked by current bug]** will crash or fail to compile until the noted bug is fixed; comment them out in your main for now.

## ex00 — `easyfind`

### Goal
`easyfind(T &container, int value)` returns an iterator to the first matching element, or throws when not found.

### Cases
- [ ] **Found (vector, middle):** container `{1, 2, 3}` find `2` -> iterator points to `2`.
- [ ] **Found (first element):** `{10, 20, 30}` find `10`.
- [ ] **Found (last element):** `{10, 20, 30}` find `30`.
- [ ] **Duplicate values:** `{1, 2, 2, 3}` find `2` -> returns first match (iterator to first `2`).
- [ ] **Not found:** `{1, 2, 3}` find `99` -> throws `easyfind_exception<int>`.
- [ ] **Exception contents:** catch `easyfind_exception<int>` and verify `what()` is meaningful and `what_data()` returns the searched value (`99`).
- [ ] **Empty container:** empty `std::vector<int>` find `0` -> throws.
- [ ] **Negative numbers:** `{-5, -1, 0, 4}` find `-1` / find `-2`.
- [ ] **Different container type (`std::list`):** push values, find existing and missing.
- [ ] **Different container type (`std::deque`):** find existing and missing.
- [ ] **Returned iterator is usable:** find value in a non-const container, modify through returned iterator (`*it = ...`), confirm container changed.
- [ ] **Single element container:** `{42}` find `42` (found) and find `7` (throws).

### Notes
- Signature is `easyfind(T& ref, int to_find)` (non-const). A `const` container will not bind to this signature; decide whether you want to support `const T&` overload.
- Current implementation works for sequence containers with `begin()/end()` and `int` elements (as intended).

## ex01 — `Span`

### Goal
Store up to `N` integers and compute shortest/longest span; support bulk insertion.

### Cases

#### Construction / basic
- [ ] **Subject basic case:** capacity `5`, add `6,3,17,9,11` -> shortest `2`, longest `14`.
- [ ] **Capacity 0:** `Span sp(0);` then `addNumber(1)` should throw (full).
- [ ] **Capacity 1:** can add one number, but span queries should throw (need >= 2).

#### addNumber / limits
- [ ] **Fill exactly to capacity:** adding `N` numbers succeeds.
- [ ] **Overflow past capacity:** adding `N+1`th number throws (`std::overflow_error` / expected exception).
- [ ] **Negative numbers:** `-10, -20, 0, 5` spans computed correctly.
- [ ] **Duplicates:** `{5, 5, 10}` -> shortest span `0`.
- [ ] **All same values:** `{7,7,7,7}` -> shortest `0`, longest `0`.

#### shortestSpan / longestSpan
- [ ] **Empty span:** no numbers added -> both throw.
- [ ] **Only one number:** both throw.
- [ ] **Two numbers:** shortest == longest == abs difference.
- [ ] **Unsorted input:** input not sorted; result must still be correct.
- [ ] **INT_MIN / INT_MAX:** `Span(2)` with `INT_MIN`, `INT_MAX` -> check expected values.
  - Note: current implementation returns `int` (`max-min`), which can overflow signed `int` for this case (undefined behavior). Worth testing to observe.

#### Copy / assignment (deep copy)
- [ ] **Copy constructor deep copy:** copy `b(a)`, mutate `a`, `b` unchanged.
- [ ] **Assignment deep copy:** `c = a`, mutate `a`, `c` unchanged.
- [ ] **Self-assignment:** `a = a` leaves object valid.
- [ ] **Copy of empty span:** copying/assigning empty span works.
- [ ] **Assign to larger/smaller span:** destination takes source contents and max size (confirm intended behavior).

#### addRange
- [ ] **Simple increasing range:** `addRange(0, 9, 10)` fills 10 values.
- [ ] **Reverse range:** `addRange(10, 0, 5)` (descending) behaves as intended.
- [ ] **amount == 0:** define/verify expected behavior. **[potential bug]** current code divides by `amount` (`abs(end-start) / amount`) -> division by zero.
- [ ] **amount larger than range width:** currently rejected by `amount > abs(end-start)`; confirm this matches your intended rule.
- [ ] **amount causes overflow of Span capacity:** should throw when adding exceeds `_maxSize`.
- [ ] **end == start:** edge case (range width 0).
- [ ] **Large range insertion:** e.g. 10,000 numbers in one call (subject expects bulk add).

#### addRandom
- [ ] **Small random fill:** `addRandom(10)` on capacity 10 -> size becomes 10.
- [ ] **Random fill to exact capacity:** succeeds.
- [ ] **Random fill past capacity:** throws when overfilling.
- [ ] **Large random fill (10000):** subject stress case.
- [ ] **Repeated calls:** call `addRandom` twice; confirm it appends and respects remaining capacity.

#### Accessors / output
- [ ] **getAtIndex valid:** returns correct value.
- [ ] **getAtIndex out of bounds:** index `== size` and very large index throw.
- [ ] **getSize:** 0 initially, increments after adds.
- [ ] **operator<<:** prints all stored values. Note: current implementation writes to `std::cout` instead of the passed `ostream &o`.

### Known implementation issues to keep in mind while testing
- [ ] **Does not compile with C++98 + -Wall -Wextra -Werror as-is:** `span.cpp` uses `nullptr` and has a signed/unsigned comparison (`amount > abs(end-start)`) triggering `-Werror`. Fix/adjust before compiling, or compile without the flags temporarily for isolated logic tests.
- [ ] **`addRange` divide-by-zero risk:** `amount == 0` is not guarded.
- [ ] **`shortestSpan` integer width:** result is stored as `int`; extreme differences can overflow.

## ex02 — `MutantStack`

### Goal
A stack that is iterable like its underlying container, while remaining compatible with `std::stack`.

### Cases

#### Basic stack behavior
- [ ] **Subject test:** push `5,17`, check `top()`, `pop()`, check `size()`, push `3,5,737,0`, iterate from `begin()` to `end()` and print values.
- [ ] **`std::stack` compatibility:** `std::stack<int> s(mstack);` compiles and copies content.
- [ ] **empty():** true on new stack, false after push.
- [ ] **push/top/pop/size sequence:** LIFO behavior preserved.
- [ ] **Single element:** push one, iterate once, iterator reaches end.

#### Iterator behavior
- [ ] **begin() == end() on empty stack.**
- [ ] **Forward iteration order:** bottom-to-top order matches underlying container (`5,3,5,737,0` in subject case).
- [ ] **Iterator increment/decrement:** `++it; --it;` returns to same element.
- [ ] **Modify through iterator:** increment each value via iterator; verify stack contents/top changed.
- [ ] **end() is past-the-end:** do not dereference; loop condition only.
- [ ] **Multiple passes:** iterate twice over same stack, same results.

#### Const iterators
- [ ] **Const object iteration:** `const MutantStack<int>` can call `begin()/end()` and iterate with `const_iterator`. **[blocked by current bug if you copy-construct]** (see below); test using a `const` reference to an existing stack instead.
- [ ] **Const iterator cannot modify (compile-time check):** `*it = ...` on `const_iterator` should fail to compile.

#### Reverse iterators
- [ ] **rbegin()/rend():** iterates in reverse (top-to-bottom).
- [ ] **const reverse iterators:** on a const stack/reference. **[blocked by copy-construct bug if you create a const copy]**.

#### Copy / assignment (deep copy)
- [ ] **Copy constructor deep copy:** `MutantStack<int> copy(m);` then mutate/pop one; originals differ. **[blocked by current bug]**
- [ ] **Assignment operator deep copy:** `b = a;` then mutate `a`; `b` unchanged. **[blocked by current bug]**
- [ ] **Self-assignment:** `a = a;` still valid. **[blocked by current bug]**
- [ ] **Copy empty stack:** **[blocked by current bug]**
- [ ] **Chained assignment:** `a = b = c;` (if supported). **[blocked by current bug]**

#### Type/generic behavior
- [ ] **Different value type:** `MutantStack<std::string>` push/iterate/top.
- [ ] **Larger data set:** many pushes, iterate all elements.
- [ ] **Interleaved push/pop then iterate:** confirms iterator sees current container state.

#### Comparison sanity check
- [ ] **Same sequence as `std::list`:** perform same push/pop sequence on `std::list` and `MutantStack`, compare printed iteration output (subject suggests this).

### Known implementation issues to keep in mind while testing
- [ ] **Copy constructor / assignment causes infinite recursion (stack overflow / segfault):** `MutantStack(MutantStack& other) { *this = other; }` calls `operator=`, and `operator=` returns `MutantStack` by value (not `MutantStack&`), which constructs a temporary and calls the copy constructor again. This blocks copy/assign tests and any code that copies by value.
- [ ] **Copy constructor / assignment take non-const reference:** cannot copy from a `const MutantStack`. Use `const MutantStack&`.
- [ ] **Iterator typedef is tied to `std::stack<T>::container_type`:** this is good/flexible; tests should still pass with default underlying deque.
