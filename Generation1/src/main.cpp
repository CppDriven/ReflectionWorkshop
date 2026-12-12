import std;

namespace
{

struct EasyCoordinate
{
    int x{};
    int y{};
};

struct Coordinate;

consteval
{
    define_aggregate(^^Coordinate,
        {
            data_member_spec(^^int, {.name = "x"}),
            data_member_spec(^^int, {.name = "y"})
        });
}


} // namespace


int main()
{
    EasyCoordinate co1{242, 242};
    std::println("{}", co1.y);

    Coordinate co2{242242, 242242};
    std::println("{}", co2.y);
}
