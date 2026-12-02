#pragma once
#include<concepts>
#include<type_traits>
#include<utility>
#include<ranges>
#include<span>
#include<QString>
#include<spine/SpineString.h>
#include<spine/Vector.h>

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

template<typename From>
    requires std::same_as<From, std::remove_cvref_t<From>>
struct qspine_traits{};

template<std::ranges::input_range R>
    requires std::same_as<R, std::remove_cvref_t<R>>
struct qspine_traits<R>
{
    using value_type = std::ranges::range_value_t<R>;
};

template<template<typename>typename Container>
auto qspine_cast(auto&& a)
    requires requires{ typename qspine_traits<std::remove_cvref_t<decltype(a)>>::value_type; }
{
    return qspine_cast<Container<typename qspine_traits<std::remove_cvref_t<decltype(a)>>::value_type>>(std::forward<decltype(a)>(a));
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

template<typename T>
struct qspine_traits<spine::Vector<T>>
{
    using value_type = spine::Vector<T>::value_type;
};

template<typename T>
struct qspine<std::span<T>, spine::Vector<T>>
{
    static std::span<T> cast(spine::Vector<T>& c)
    {
        return std::span{c.buffer(), c.size()};
    }
};