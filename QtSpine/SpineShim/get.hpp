#pragma once
#include<memory>
#include"Version.hpp"

namespace SpineShim
{
#if SPINE_MAJOR_VERSION >= 4 && SPINE_MINOR_VERSION >= 3
    template<typename type>
    inline type& get(type* ptr)noexcept
    {
        return *ptr;
    }
    template<typename type>
    inline type& get(std::unique_ptr<type>& ptr)noexcept
    {
        return *ptr;
    }
#else
    template<typename type>
    inline type* get(type* ptr)noexcept
    {
        return ptr;
    }
    template<typename type>
    inline type* get(std::unique_ptr<type>& ptr)noexcept
    {
        return ptr.get();
    }
#endif
}