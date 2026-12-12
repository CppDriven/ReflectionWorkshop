import std;

/// dealing with vector<int> here and span<const int>,
/// same applies for std::string and string_view

namespace
{

constexpr std::vector<int> generateData(int limit)
{
    std::vector<int> cont;
    for(int x{}; x < limit; ++x)
    {
        if(x % 2 == 0)
        {
            cont.push_back(x);
        }
    }
    return cont;
}

constexpr int countEvenNumbers(int limit)
{
    int count{};
    for(int x{}; x < limit; ++x)
    {
        if(x % 2 == 0)
        {
            ++count;
        }
    }
    return count;
}

template <std::size_t N>
constexpr std::array<int, N> generateEvenNumbers(int limit)
{
    std::array<int, N> cont{};
    std::size_t index{};
    for(int x{}; x < limit; ++x)
    {
        if(x % 2 == 0)
        {
            cont[index] = x;
            ++index;
        }
    }
    return cont;
}

consteval std::span<const int> foo(int limit)
{
    std::vector<int> cont = generateData(limit);
    return std::define_static_array(cont);
}

/// consteval since "std::define_static_array" is consteval
consteval std::span<const int> generateEvenNumbers(int limit)
{
    std::vector<int> cont;
    for(int x{}; x < limit; ++x)
    {
        if(x % 2 == 0)
        {
            cont.push_back(x);
        }
    }
    return std::define_static_array(cont);
}

} // namespace

int main()
{
    {
        const auto cont = generateData(10);
        std::println("{}", cont);
    }

    {
//        constexpr auto cont = generateData(10); /// does not compile
//        std::println("{}", cont);
    }

    {
        constexpr int limit{10};
        constexpr auto size{countEvenNumbers(limit)};
        constexpr auto cont = generateEvenNumbers<size>(limit);
        std::println("{}", cont);

        static_assert(cont[1] == 2);
    }

    /// what also would work, if the generating function would store things in a static array for example
    ///  which is afterwards treated as const, that array lives as such in the
    ///  static binary storage (.rodata)  ==> lifetime okay accessible at run-time

    /// that's what's define_static_array does, and it returns a span<const T> to it

    /// C++26 : define_static_array
    {
        constexpr auto cont = generateEvenNumbers(10);
        std::println("{}", cont);

        static_assert(cont[1] == 2);
    }
    {
        auto cont = generateEvenNumbers(10);
        std::println("{}", cont);
    }
    {
        constexpr auto cont = foo(10);
        std::println("{}", cont);

        static_assert(cont[1] == 2);
    }

    {
        auto cont = std::define_static_array(generateData(10));
        std::println("{}", cont);
    }
}
