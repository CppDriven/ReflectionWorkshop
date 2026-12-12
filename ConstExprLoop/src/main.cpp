import std;

namespace
{


constexpr int loopX(int a, int b)
{
    int sum{};
    std::vector vec{a, b};
    for(const auto x : vec)
//    for(constexpr auto x : vec)  /// it can't be constexpr
    {
        sum += x;
    }
    return sum;
}

} // namespace

int main(int argc, char**)
{
    std::println("{}", loopX(argc, 1));
    static_assert(3 == loopX(1, 2));

    return 0;
}

/**

The Core Reason

In C++, a constexpr variable must be initialized with a core constant expression,
meaning its value must be strictly determinable at compile time from a constant expression.

Even though loopX can be evaluated at compile time, the elements inside a std::vector accessed
during a range-based for loop do not satisfy this requirement for two main reasons:

1) Iterator Dereferencing is Not a Constant Expression:
    A range-based for loop under the hood uses iterators and dereferences them (*it).
    In C++, the result of dereferencing a container iterator is not considered a core constant expression by the compiler.

2) Function Parameters:
    a and b are regular function parameters.
    While a constexpr function can be called at compile time, its parameters inside the function body are not implicitly constexpr values;
    they are runtime values provided by the caller.

Summary

const simply means “I promise not to modify this variable.” constexpr means “This value is a compile-time constant.”

Because the elements of a std::vector are treated as runtime data during iteration
(regardless of whether the vector itself is temporary or allocated in a constexpr context),
the compiler cannot treat x as a compile-time constant, resulting in a compilation error.

*/
