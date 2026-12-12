import std;

namespace
{

template<typename E>
requires std::is_enum_v<E>
constexpr auto enumToString(E value)
{
    std::string label{"unknown"};
    template for(constexpr auto& e : std::define_static_array(
                             std::meta::enumerators_of(^^E)))
    {
        if (value == [:e:])
        {
            label = std::meta::identifier_of(e);
        }
    }
    return label;
}

enum class Color { Transparent, Red = 2, Green, Blue = 8, Yellow };

} // namespace

int main()
{
    Color color{Color::Green};
    std::println("The grass is {}", enumToString(color));

    Color color2{242};
    std::println("The grass is {}", enumToString(color2));
}
