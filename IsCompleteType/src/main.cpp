import std;

namespace
{
class Foo;

constexpr auto refl = ^^Foo;
constexpr auto isComplete1 = std::meta::is_complete_type(refl);

class Foo
{
    int a;
};

constexpr auto isComplete2 = std::meta::is_complete_type(^^Foo);
constexpr auto isComplete3 = std::meta::is_complete_type(refl);

} // namespace

int main()
{
    std::println("Res: {}", isComplete1);
    std::println("Res: {}", isComplete2);
    std::println("Res: {}", isComplete3);
}
