import std;

namespace foo
{
int bar(int x)
{
    return x;
}
}

struct Coordinate
{
    int x{};
    int y{};

    void callMe(){}
};

int main()
{
    int lock{242};

    /// all of them need to be constexpr ==> compile time reflection !
    constexpr auto refl1 = ^^foo;
    constexpr auto refl2 = ^^lock;
    constexpr auto refl3 = ^^Coordinate;
    constexpr auto refl4 = ^^int;
    constexpr auto refl5 = ^^foo::bar;
    constexpr auto refl6 = ^^Coordinate::x;
    constexpr auto refl7 = ^^Coordinate::callMe;

    std::println("{} : {}", identifier_of(refl1), display_string_of(refl1));
    std::println("{} : {}", identifier_of(refl2), display_string_of(refl2));
    std::println("{} : {}", identifier_of(refl3), display_string_of(refl3));
    //std::println("{}", identifier_of(refl4));  does not have an identifier
    //       -- mental model, did we name it 'explicitly'
    std::println(" : {}", display_string_of(refl4));
    std::println("{} : {}", identifier_of(refl5), display_string_of(refl5));
    std::println("{} : {}", identifier_of(refl6), display_string_of(refl6));
    std::println("{} : {}", identifier_of(refl7), display_string_of(refl7));


    typename [: refl4 :] theTarget = 242;
    std::println("{}", theTarget);

}
