import std;

namespace
{

struct SkipFromPrinting {};

struct Coordinate
{
    int x{10};
    int y{20};
    [[=242, =SkipFromPrinting{}]] std::mutex mMutex{}; /// imagine a real class with a mutex member
};

void inspectAnnotations()
{
    constexpr auto refl{^^Coordinate::mMutex};

    template for (constexpr auto anno : define_static_array(
                        std::meta::annotations_of(refl)))
    {
        std::println("{}", display_string_of(anno));
    }

    std::println("");

    template for (constexpr auto anno : define_static_array(
                        std::meta::annotations_of_with_type(refl, ^^SkipFromPrinting)))
    {
        std::println("{}", display_string_of(anno));
    }
}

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
            constexpr auto anno = define_static_array(
                        annotations_of_with_type(member, ^^SkipFromPrinting));
            if constexpr (anno.empty())
            {
                delim();
                std::format_to(out, ".{} = {}",  identifier_of(member), t.[:member:]);
            }
        }

        std::format_to(out, "}}");
        return out;
    }
};

} // namespace

template <> struct std::formatter<Coordinate> : UniversalFormatter { };

int main()
{
    inspectAnnotations();
    std::println("{}", Coordinate());
}
