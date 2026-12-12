import std;

namespace
{
template<typename E>
requires std::is_enum_v<E>
constexpr void printEnumerators()
{
    template for(constexpr auto e :
        std::define_static_array(std::meta::enumerators_of(^^E)))
    {
        constexpr auto foo{std::meta::identifier_of(e)};
        std::println("{} ", foo);
    }
}

enum class Color
{
    Transparent,
    Red = 2,
    Green,
    Blue = 8,
    Yellow
};

enum class Answer
{
    Yes,
    No
};

} // namespace

int main()
{
    printEnumerators<Color>();
    std::println();
    printEnumerators<Answer>();
}
