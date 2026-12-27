// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for full details.

#ifndef __WSTL_FUNCTIONBASE_HPP__
#define __WSTL_FUNCTIONBASE_HPP__

#include "Platform.hpp"


namespace wstl {
    // Nullary function
    
    /// @brief Template for nullary function traits, functions that take no arguments
    /// @tparam Return Return type of the function
    /// @deprecated Use `wstl::Function` instead
    /// @ingroup functional
    template<typename Return>
    struct NullaryFunction {
        typedef Return ResultType;
    };

    // Unary function
    
    /// @brief Template for unary function traits, functions that take one argument
    /// @tparam Arg Type of the argument
    /// @tparam Return Return type of the function
    /// @deprecated Use `wstl::Function` instead
    /// @ingroup functional
    /// @see https://en.cppreference.com/w/cpp/utility/functional/unary_function
    template<typename Arg, typename Return>
    struct UnaryFunction {
        typedef Return ResultType;
        typedef Arg ArgumentType;
    };

    // Binary function

    /// @brief Template for binary function traits, functions that take two arguments
    /// @tparam Arg1 Type of the first argument
    /// @tparam Arg2 Type of the second argument
    /// @tparam Return Return type of the function
    /// @deprecated Use `wstl::Function` instead
    /// @ingroup functional
    /// @see https://en.cppreference.com/w/cpp/utility/functional/binary_function
    template<typename Arg1, typename Arg2, typename Return>
    struct BinaryFunction {
        typedef Return ResultType;
        typedef Arg1 FirstArgumentType;
        typedef Arg2 SecondArgumentType;
    };

    // Function base

    /// @brief Base template for encapsulating callable objects
    /// @tparam Signature The function signature (`Return(Args...)`)
    /// @note In C++98 it supports maximum two arguments
    /// @ingroup functional
    template<typename Signature>
    class FunctionBase;

    #ifdef __WSTL_CXX11__
    template<typename Return, typename... Args>
    class FunctionBase<Return(Args...)> {
    public:
        typedef Return ResultType;

        virtual ~FunctionBase() {}

        virtual Return operator()(Args...) const = 0;
    };
    #else
    template<typename Return, typename Arg1, typename Arg2>
    class FunctionBase<Return(Arg1, Arg2)> : BinaryFunction<Arg1, Arg2, Return> {
    public:
        virtual ~FunctionBase() {}

        virtual Return operator()(Arg1, Arg2) const = 0;
    };

    template<typename Return, typename Arg>
    class FunctionBase<Return(Arg)> : UnaryFunction<Arg, Return> {
    public:
        virtual ~FunctionBase() {}

        virtual Return operator()(Arg) const = 0;
    };

    template<typename Return>
    class FunctionBase<Return()> : NullaryFunction<Return> {
    public:
        virtual ~FunctionBase() {}

        virtual Return operator()() const = 0;
    };
    #endif
}

#endif
