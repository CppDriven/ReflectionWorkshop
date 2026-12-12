import std;

struct Coordinate
{
    int x{10};
    int y{20};
private:    /// to make the case for unchecked()
    int z{30};
};


struct EnumFormatter
{
    constexpr auto parse(auto& ctx) { return ctx.begin(); }

    template<typename E>
    requires std::is_enum_v<E>
    auto format(const E& value, auto& ctx) const
    {
        std::string_view label{"unknown"};
        template for(constexpr auto& enu : std::define_static_array(
                                std::meta::enumerators_of(^^E)))
        {
            if (value == [:enu:])
            {
                label = std::meta::identifier_of(enu);
                break;
            }
        }
        auto out = ctx.out();
        std::format_to(out, "{}", label);
        return out;
    }
};

struct UniversalFormatter
{
    constexpr auto parse(auto& ctx) { return ctx.begin(); }

    template<typename T>
    auto format(const T& t, auto& ctx) const
    {
        auto out = ctx.out();

        std::string_view typeName = "unnamed";
        if constexpr (has_identifier(^^T))
        {
            typeName = identifier_of(^^T);
        }
        std::format_to(out, "{}{{", typeName);

        auto delim = [first = true, &out]() mutable
        {
            if (!first)
            {
                std::format_to(out, ", ");
            }
            first = false;
        };

        constexpr auto access_ctx = std::meta::access_context::unchecked();

        template for (constexpr auto base : define_static_array(bases_of(^^T, access_ctx)))
        {
            delim();
            std::format_to(out, "{}", (typename [: type_of(base) :] const&)(t));
        }

        template for (constexpr auto member :
                        define_static_array(nonstatic_data_members_of(^^T, access_ctx)))
        {
            delim();
            std::format_to(out, ".{} = {}",  identifier_of(member), t.[:member:]);
        }

        std::format_to(out, "}}");
        return out;
    }
};

enum class Color
{
    Green,
    Red
};

template <> struct std::formatter<Color> : EnumFormatter { };

struct Colors
{
    int x{0};
    int& y{x}; // look a reference --> works,  but not for typed pointer, needs extra care
    //int* z{&x};
    void* z{&x};
    Color col{Color::Green};
};

template <> struct std::formatter<Colors> : UniversalFormatter { };


template <> struct std::formatter<Coordinate> : UniversalFormatter { };

struct CoordinatePair
{
    Coordinate co1;
    Coordinate co2;
    double dbl{2.42};
};

template <> struct std::formatter<CoordinatePair> : UniversalFormatter { };

struct Base1
{
    int time{100};
};

struct Base2
{
    int fifthDimension{5};
};

struct CoordinateDer: public Base1, private Base2
{
    int x{10};
    int y{20};
private:
    int z{30};
};

struct CoordinatePairDer
{
    CoordinateDer co1;
    CoordinateDer co2;
    double dbl{2.42};
};

template <> struct std::formatter<Base1> : UniversalFormatter { };
template <> struct std::formatter<Base2> : UniversalFormatter { };
template <> struct std::formatter<CoordinateDer> : UniversalFormatter { };
template <> struct std::formatter<CoordinatePairDer> : UniversalFormatter { };

struct Foo
{
    int a{0};
    struct
    {
        int iii{242};
    } b;
};

template <> struct std::formatter<decltype(Foo::b)> : UniversalFormatter { };
template <> struct std::formatter<Foo> : UniversalFormatter { };

int main()
{
    std::println("{}", Colors{});
    std::println("{}", Color{Color::Red});
    std::println("{}", Color{242});

    std::println();

    std::println("{}", Coordinate{});
    std::println("{}", CoordinatePair{});

    std::println("{}", CoordinateDer{});
    std::println("{}", CoordinatePairDer{});

    std::println("{}", Foo{});
}
