import std;

namespace
{
consteval auto buildArryType()
{
    std::meta::info templ = ^^std::array;

    // std::array template has 2 arguments, type and N

    std::vector<std::meta::info> args
    {
        ^^int,
        std::meta::reflect_constant(4)
    };

    // Substitute the arguments into the template
    //  ==>  reflection of: std::array<int, 4>
    return std::meta::substitute(templ, args);
}

} // namespace

int main()
{
    using MyArray = typename [: buildArryType() :];

    MyArray arr = {1, 2, 3, 4};

    std::println("{}", arr);

    std::array<int, 4> arr2{10, 20, 30, 40};
    std::println("{}", arr2);
}
