import std;

namespace
{

struct Options
{
    std::string name{"Front"};
    int shares{242};    // by default we buy 242 shares
    //double dbl{3.14};     /// uncomment (and it is supported, just like that) and play with the command line option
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

        auto iss = std::stringstream(it[1]);
        if (iss >> opts.[:member:]; !iss)
        {
            std::println(std::cerr, "Failed to parse option {} into a {} ", *it, display_string_of(type_of(member)));
            std::exit(1);
        }
    }

    return opts;
}

} // namespace

int main(int argc, char* argv[])
{
    const std::vector<std::string_view> args(argv + 1, argv + argc);

    const auto options = parseOptions<Options>(args);

    std::println("{}", options.name);
    std::println("{}", options.shares);
    //std::println("{}", options.dbl);

    return 0;
}
