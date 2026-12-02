#pragma once
#include<QDebug>
#include<QString>
#include<cstdlib>
#include<cstdio>
#include<cassert>

namespace error_handling
{
    inline void warn(const QString& s)
    {
        qWarning().noquote() << s;
    }

    using cstring_t = const char*;
    [[noreturn]] inline void panic(cstring_t s)noexcept
    {
        std::fputs(s, stderr);
        std::fputc('\n', stderr);
        std::fflush(stderr);
        std::abort();
    }
}
#ifndef NDEBUG

//#define ASSERT(...) assert((__VA_ARGS__))

#include<utility>
struct _LOG_print_t
{
    QDebug os;
    _LOG_print_t& operator=(auto&& a)
    {
        os<<std::forward<decltype(a)>(a);
        return *this;
    }
    _LOG_print_t& operator,(auto&& a)
    {
        return *this = std::forward<decltype(a)>(a);
    }
};
#define LOG _LOG_print_t{qDebug()}=

#include<initializer_list>
#include<ranges>

template <typename T>
constexpr bool is_in_list(T v, std::initializer_list<T> list)noexcept
{
    for(const auto& a : list)
        if(a == v)
            return true;
    return false;
}
template <typename T>
constexpr bool is_in_list(T v, const std::ranges::input_range auto& list)noexcept
{
    for(const auto& a : list)
        if(a == v)
            return true;
    return false;
}
static_assert(is_in_list(1,{1,2,3}));

#include<cstddef>
#include<array>
#include<concepts>
#include<type_traits>
#include<utility>

template <typename T, std::size_t N>
struct in_list : std::array<T, N>
{
    friend constexpr bool operator->*(T v, const in_list<T, N>& list)noexcept
    {
        return is_in_list(v,list);
    }
};
template <typename T, typename... Ts>
    requires (std::same_as<T, Ts> && ...)
in_list(T, Ts...) -> in_list<T, 1 + sizeof...(Ts)>;

template <typename T, typename... Ts>
    requires (std::same_as<T, Ts> && ...)
constexpr auto is_in(T&& v, Ts&&... vs) noexcept
    -> in_list<std::remove_cvref_t<T>, 1 + sizeof...(Ts)>
{
    return {std::forward<T>(v), std::forward<Ts>(vs)...};
}

static_assert(0->*in_list{1,2,3} == false);
static_assert(2->*is_in(1,2,3) == true);

#include<spine/BlendMode.h>
#include<spine/Atlas.h>

template<typename T>
    requires std::is_enum_v<T>
constexpr auto is_in_enum()noexcept;

template<>
constexpr auto is_in_enum<spine::BlendMode>()noexcept
{
    return in_list{
        spine::BlendMode_Normal,
        spine::BlendMode_Additive,
        spine::BlendMode_Multiply,
        spine::BlendMode_Screen };
}

template<>
constexpr auto is_in_enum<spine::TextureFilter>()noexcept
{
    return in_list{
        spine::TextureFilter_Unknown,
        spine::TextureFilter_Nearest,
        spine::TextureFilter_Linear,
        spine::TextureFilter_MipMap,
        spine::TextureFilter_MipMapNearestNearest,
        spine::TextureFilter_MipMapLinearNearest,
        spine::TextureFilter_MipMapNearestLinear,
        spine::TextureFilter_MipMapLinearLinear };
}

template<>
constexpr auto is_in_enum<spine::TextureWrap>()noexcept
{
    return in_list{
        spine::TextureWrap_MirroredRepeat,
        spine::TextureWrap_ClampToEdge,
        spine::TextureWrap_Repeat };
}

#endif//NDEBUG