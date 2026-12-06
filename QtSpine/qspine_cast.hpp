#pragma once
#include<concepts>
#include<type_traits>
#include<utility>
#include<QString>
#include<spine/SpineString.h>
#include"SpineShim/Vector.hpp"

template<typename To, typename From>
    requires std::same_as<To, std::remove_cvref_t<To>> and std::same_as<From, std::remove_cvref_t<From>>
struct qspine{};

template<typename To>
    requires std::same_as<To, std::remove_cvref_t<To>>
inline To qspine_cast(auto&& a)
    requires requires{ {qspine<To, std::remove_cvref_t<decltype(a)>>::cast(std::forward<decltype(a)>(a))}->std::convertible_to<To>; }
{
    return qspine<To, std::remove_cvref_t<decltype(a)>>::cast(std::forward<decltype(a)>(a));
}

template<>
struct qspine<QString, spine::String>
{
    static QString cast(const spine::String& s)
    {
        return QString::fromUtf8(s.buffer(), s.length());
    }
};
template<>
struct qspine<spine::String, QString>
{
    static spine::String cast(const QString& s)
    {
        return spine::String(s.toUtf8().constData());
    }
};

namespace spine
{
    template<typename T>
    inline T* begin(spine::Vector<T>& v)noexcept
    {
        return v.buffer();
    }
    template<typename T>
    inline T* end(spine::Vector<T>& v)noexcept
    {
        return v.buffer() + v.size();
    }
}