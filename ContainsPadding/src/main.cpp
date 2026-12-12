import std;

namespace
{

// padding
struct S1
{
    int x;
    bool a;
    int y;
    bool b;
};

// padding
struct S2
{
    int x;
    bool a;
    bool b;
    int y;
};

// padding
struct S3
{
    int x;
    int y;
    bool a;
    bool b;
};

// no padding
struct S4
{
    int x;
    bool a;
    bool b;
    bool c;
    bool d;
    int y;
};

// no padding
struct S5
{
    int x;
    float y;
};

template <typename T>
constexpr auto accumulatedMemberSizes()
{
    constexpr auto ctx = std::meta::access_context::unchecked();

    std::size_t accSize{};
    template for (constexpr auto member :
                  define_static_array(nonstatic_data_members_of(^^T, ctx)))
    {
        accSize += size_of(member);
    }

    template for (constexpr auto base : define_static_array(bases_of(^^T, ctx)))
    {
        accSize += accumulatedMemberSizes<typename [: type_of(base) :]>();
    }

    return accSize;
}

template <typename T>
constexpr bool containsPadding()
{
    constexpr auto accumulatedMemberSizesAll{accumulatedMemberSizes<T>()};
    return accumulatedMemberSizesAll < sizeof(T);
}

// examples with inheritance

// padding
struct BaseX
{
    int* ptr;    // 8 bytes
    char c;      // 1 byte
                 // 7 bytes of trailing padding (to align Base to 8 bytes)
};

// padding + padding -> padding remains
struct DerivedX : BaseX
{
    bool b;      // 1 byte
};

// padding
struct BaseY
{
    int* ptr;    // 8 bytes
private:
    char c;      // 1 byte
                 // 7 bytes of trailing padding (to align Base to 8 bytes)
};

// padding + padding -> padding remains
struct DerivedY : BaseY
{
    bool b;      // 1 byte
};

// padding
struct BaseZ
{
    int* ptr;// 8 bytes
private:
    char c;  // 1 byte
             // 7 bytes of trailing padding (to align Base to 8 bytes)
};

// padding + padding -> padding gone
struct DerivedZ : BaseZ
{
    bool b1;
    std::uint16_t s;
    bool b4;
    bool b5;
    bool b6;
    bool b7;
};

// padding + no padding -> padding is back
struct DerivedZZ : BaseZ
{
    std::uint16_t s;
    bool b4;
    bool b5;
    bool b6;
    bool b7;
};

// padding was gone, and remains gone
struct MoreDerivedZ: DerivedZ
{
    std::uint64_t u;
};

struct Inner    // size 8, alignment 2
{
    bool b1;
    std::uint16_t s;
    bool b4;
    bool b5;
    bool b6;
    bool b7;
};

struct Outer    /// alignment 8 : size : 8 + 1 + 1 + 8 + xxx   = 20 + x , so x = 4 ==> 24
{
    int* ptr;    // 8 bytes
    char c;      // 1 byte
                 // 7 bytes of trailing padding (to align Base to 8 bytes)
    Inner inner;    /// this will not fill up the gaps as with inheritance !!, Inner is what it is, since it can be used elsewhere
};


} // namespace

int main()
{
    std::println("{}", containsPadding<S1>());
    std::println("{}", containsPadding<S2>());
    std::println("{}", containsPadding<S3>());
    std::println("{}", containsPadding<S4>());
    std::println("{}", containsPadding<S5>());
    std::println();

    static_assert(containsPadding<S1>());
    static_assert(containsPadding<S2>());
    static_assert(containsPadding<S3>());
    static_assert(!containsPadding<S4>());
    static_assert(!containsPadding<S5>());


    std::println("{}", containsPadding<BaseX>());
    std::println("{}", containsPadding<DerivedX>());
    std::println();

    std::println("{}", containsPadding<BaseY>());
    std::println("{}", containsPadding<DerivedY>());
    std::println();

    std::println("{}", containsPadding<BaseZ>());
    std::println("{}", containsPadding<DerivedZ>());
    std::println("{}", containsPadding<DerivedZZ>());
    std::println("{}", containsPadding<MoreDerivedZ>());
    std::println();

    static_assert(containsPadding<BaseZ>());
    static_assert(!containsPadding<DerivedZ>());
    static_assert(containsPadding<DerivedZZ>());

    std::println("{}", containsPadding<Inner>());
    std::println("{}", containsPadding<Outer>());
    static_assert(containsPadding<Inner>());
    static_assert(containsPadding<Outer>());
}
