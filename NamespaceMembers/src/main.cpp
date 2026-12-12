import std;

namespace Foo
{

struct S1
{
    int x;
    bool a;
    int y;
    bool b;
};

void doSomething();
void doSomething()
{
}

} // namespace Foo

namespace
{
void printNameSpaceMembers()
{
    constexpr auto ctx = std::meta::access_context::current();
    template for (constexpr auto m :
        std::define_static_array(members_of(^^Foo, ctx)))
    {
        std::println("{}", display_string_of(m));
    }
}

/// let's store our reflection object
/// ( it references into the AST,
///     and as such can see an updated AST later on)
constexpr auto refl{^^Foo};

} //namespace

namespace Foo
{

void doSomethingMore();
void doSomethingMore()
{
}

} // namespace Foo

namespace
{
void printNameSpaceMembers2()
{
    constexpr auto ctx = std::meta::access_context::current();
    template for (constexpr auto m :
        std::define_static_array(members_of(^^Foo, ctx)))
    {
        std::println("{}", display_string_of(m));
    }
}
}

int main()
{
    printNameSpaceMembers();

    std::println();

    printNameSpaceMembers2();

    std::println();

    {
        constexpr auto ctx = std::meta::access_context::current();
        template for (constexpr auto m :
            std::define_static_array(members_of(refl, ctx)))
        {
            std::println("{}", display_string_of(m));
        }
    }
}
