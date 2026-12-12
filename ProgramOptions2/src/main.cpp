import std;

namespace
{

struct Options
{
    std::optional<std::string> name{};
    std::optional<int> shares{};
};

template<typename T>
auto parseOptions(std::span<const std::string_view> args)
{
    T opts{};

    constexpr auto ctx = std::meta::access_context::current();
    template for (constexpr auto member : define_static_array(nonstatic_data_members_of(^^T, ctx)))
    {
        auto it = std::ranges::find_if(args,
            [](std::string_view arg)
            {
                return arg.starts_with("--") && arg.substr(2) == identifier_of(member);
            });

        if (it == args.end())
        {
            continue;
        }

        if (it + 1 == args.end())
        {
            std::println(std::cerr, "Option {} is missing a value", *it);
            std::exit(1);
        }

        // get hold of the type for our local variable
        using memOptT = typename[:type_of(member):];
        using memT = memOptT::value_type;
        memT val{};

        auto iss = std::stringstream(it[1]);
        if (iss >> val; !iss)
        {
            std::println(std::cerr, "Failed to parse option {} into a {} ", *it, display_string_of(^^memT));
            std::exit(1);
        }
        opts.[:member:] = val;
    }

    return opts;
}

} // namespace

int main(int argc, char* argv[])
{
    const std::vector<std::string_view> args(argv + 1, argv + argc);

    const auto options = parseOptions<Options>(args);

    if(options.name)
    {
        std::println("{}", *options.name);
    }
    if(options.shares)
    {
        std::println("{}", *options.shares);
    }

    return 0;
}
