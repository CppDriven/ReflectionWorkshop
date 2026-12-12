import std;

namespace
{

template <typename T>
void printMethods(bool fullDetails = false)
{
    constexpr auto ctx = std::meta::access_context::current();
    constexpr auto refl{^^T};
    constexpr auto numberMembers = members_of(refl, ctx).size();

    std::println("Number of members for {} : {}", identifier_of(refl), numberMembers);

    int methods{};
    int deleted{};
    template for (constexpr auto member :
                  define_static_array(members_of(^^T, ctx)))
    {
        if constexpr (!std::meta::is_function(member))
        {
            continue;
        }

        if constexpr (!is_deleted(member))
        {
            constexpr std::string_view name = display_string_of(member);

            std::println("  {}", name);
            if constexpr (has_identifier(member))
            {
                std::println("          with identifier {}", identifier_of(member));
            }
            ++methods;

            /// do some inspecting
            if(fullDetails)
            {
                std::println("          is_defaulted: {}", is_defaulted(member));
                std::println("          is_user_provided: {}", is_user_provided(member));
                std::println("          is_user_declared: {}", is_user_declared(member));
            }
        }
        // extra: let's also count the deleted functions
        if constexpr (is_deleted(member))
        {
            ++deleted;
        }
    }
    std::println("Number of methods for {} : {}", identifier_of(refl), methods);
    std::println("Number of deleted methods for {} : {}", identifier_of(refl), deleted);
    std::println();
}

struct Test1
{
    int x{};
    int y{};

    void doSomething() {};
};

struct Test2
{
    int x{};
    int y{};

    Test2(int);     // just declared is already enough
    void doSomething() {};
};

struct Test3
{
    int x{};
    int y{};

    Test3();     // just declared is already enough
    void doSomething() {};
};

struct Test4
{
    int x{};
    int y{};

    ~Test4() = default;     // just declared is already enough, but here also the typical mistake of setting it to default, while not needed at all
    void doSomething() {};
};

struct Test5
{
    int x{};
    int y{};

    Test5(const Test5&);     // just declared is already enough
    void doSomething() {};
};

struct Test6
{
    int x{};
    int y{};

    Test6& operator=(const Test6&);     // just declared is already enough
    void doSomething() {};
};

struct Test7
{
    int x{};
    int y{};

    Test7(const Test7&&);     // just declared is already enough
    void doSomething() {};
};

struct Test8
{
    int x{};
    int y{};

    Test8& operator=(const Test8&&);     // just declared is already enough
    void doSomething() {};
};


struct SpaceShip
{
    int x{};
    int y{};

    auto operator<=>(const SpaceShip&) const = default;
    void doSomething() {};
};


struct OverDisable1
{
    int x{};
    int y{};

    void doSomething() {};

    OverDisable1(const OverDisable1&) = delete;
    OverDisable1& operator=(const OverDisable1&) = delete;
};

struct OverDisable2
{
    int x{};
    int y{};

    void doSomething() {};

    OverDisable2(const OverDisable2&) = delete;
    OverDisable2& operator=(const OverDisable2&) = delete;

    OverDisable2(const OverDisable2&&) = delete;
    OverDisable2& operator=(const OverDisable2&&) = delete;
};


struct DesDeMovA
{
    int x{};
    int y{};

    void doSomething() {};

    DesDeMovA& operator=(const DesDeMovA&&) = delete;
};

struct Test3Bis
{
    int x{};
    int y{};

    Test3Bis() = default;
    void doSomething() {};
};


} // namespace


int main()
{
    printMethods<Test1>();
    printMethods<Test2>();
    printMethods<Test3>();
    printMethods<Test4>();
    printMethods<Test5>();
    printMethods<Test6>();
    printMethods<Test7>();
    printMethods<Test8>();

    printMethods<SpaceShip>();


    printMethods<OverDisable1>();
    printMethods<OverDisable2>();
    printMethods<DesDeMovA>();

    printMethods<Test3>(true);
    printMethods<Test3Bis>(true);
}
