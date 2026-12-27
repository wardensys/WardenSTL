// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// This file is inspired by the Embedded Template Library (ETL)'s error_handler.h,
// but it has been re-implemented with custom logic for WardenSTL.
//
// Licensed under the MIT License. See LICENSE file for details.

#ifndef __WSTL_ERRORHANDLER_HPP__
#define __WSTL_ERRORHANDLER_HPP__

#include "private/Platform.hpp"
#include "private/FunctionBase.hpp"
#include "NullPointer.hpp"
#include "Exception.hpp"

#ifdef __WSTL_ASSERT_SUPPORT__
#include <assert.h>
#endif


/// @defgroup error_handler Error Handler
/// @brief Error handler for when throwing exceptions is not required
/// @ingroup wstl

// Defines introduced

/// @def __WSTL_HANDLE_ERRORS__
/// @brief If defined, the error handler functionality will be enabled with `ErrorHandler` class
/// @ingroup error_handler
#ifdef __DOXYGEN__
    #define __WSTL_HANDLE_ERRORS__ 
#endif

/// @def __WSTL_ASSERT_SUPPORT__
/// @brief If defined, enables assert from `assert.h` in error handling macros
/// @details However, the library will prioritize usage of `ErrorHandler` functions if they are enabled
/// @ingroup error_handler
#ifdef __DOXYGEN__
    #define __WSTL_ASSERT_SUPPORT__ 
#endif

/// @def __WSTL_CHECK_PUSHPOP__
/// @brief If defined, push/pop operations in containers will be checked, and in case of error the exception will be thrown
/// @ingroup error_handler
#ifdef __DOXYGEN__
    #define __WSTL_CHECK_PUSHPOP__ 
#endif

#ifdef __WSTL_HANDLE_ERRORS__
namespace wstl {
    /// @brief Error handler class
    /// @note Requires `__WSTL_HANDLE_ERRORS__` to be defined
    /// @ingroup error_handler
    class ErrorHandler {
    public:
        /// @brief Sets function that will be called when an exception occurs
        /// @param function Function interface class that takes `const Exception&` as a parameter
        /// @warning The function must be valid for the lifetime of the program, as it will be stored as a pointer
        static void SetCallback(const FunctionBase<void(const Exception&)>& function) {
            GetCallback() = &function;
        }

        /// @brief Clears the callback function
        static void ClearCallback() {
            GetCallback() = NullPointer;
        }

        /// @brief Calls the error handler function
        /// @param exception Exception that occurred
        static void Error(const Exception& exception) {
            const FunctionBase<void(const Exception&)>* function = GetCallback();
            if(function != NullPointer) (*function)(exception);
        }
    
    private:
        /// @brief Gets the pointer to the callback function
        static const FunctionBase<void(const Exception&)>*& GetCallback() {
            static const FunctionBase<void(const Exception&)>* function = NullPointer;
            return function;
        }
    };

    namespace __private {
        inline void __ErrorHandlerError(const Exception& exception) {
            ErrorHandler::Error(exception);
        }
    }
}
#endif

// Private defines

#ifdef __WSTL_EXCEPTIONS__
    #ifdef __WSTL_HANDLE_ERRORS__
        #define __WSTL_ASSERT__(condition, exception) do {                  \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                wstl::ErrorHandler::Error((exception));                     \
                throw((exception));                                         \
            }                                                               \
        } while(false)

        #define __WSTL_ASSERT_RETURN__(condition, exception) do {           \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                wstl::ErrorHandler::Error((exception));                     \
                throw((exception));                                         \
            }                                                               \
        } while(false)

        #define __WSTL_ASSERT_RETURNVALUE__(condition, exception, value) do {   \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {        \
                wstl::ErrorHandler::Error((exception));                         \
                throw((exception));                                             \
            }                                                                   \
        } while(false)

        #define __WSTL_THROW__(exception) do {                  \
            wstl::ErrorHandler::Error((exception));             \
            throw((exception));                                 \
        } while(false)

        #define __WSTL_THROW_RETURN__(exception) do {           \
            wstl::ErrorHandler::Error((exception));             \
            throw((exception));                                 \
        } while(falses)

        #define __WSTL_THROW_RETURNVALUE__(exception, value) do {   \
            wstl::ErrorHandler::Error((exception));                 \
            throw((exception));                                     \
        } while(false)
    #else
        #define __WSTL_ASSERT__(condition, exception) do {                                  \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ throw((exception));  \
        } while(false)

        #define __WSTL_ASSERT_RETURN__(condition, exception) do {           \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                throw((exception));                                         \
            }                                                               \
        } while(false)

        #define __WSTL_ASSERT_RETURNVALUE__(condition, exception, value) do {   \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {        \
                throw((exception));                                             \
            }                                                                   \
        } while(false)

        #define __WSTL_THROW__(exception) do {  \
            throw((exception));                 \
        }

        #define __WSTL_THROW_RETURN__(exception) do {   \
            throw((exception));                         \
        } while(false)

        #define __WSTL_THROW_RETURNVALUE__(exception, value) do {   \
            throw((exception));                                     \
        } while(false)
    #endif
#else
    #ifdef __WSTL_HANDLE_ERRORS__
        #define __WSTL_ASSERT__(condition, exception) do {              \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__  \
                wstl::ErrorHandler::Error((exception));                 \
        } while(false)

        #define __WSTL_ASSERT_RETURN__(condition, exception) do {           \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                wstl::ErrorHandler::Error((exception));                     \
                return;                                                     \
            }                                                               \
        }

        #define __WSTL_ASSERT_RETURNVALUE__(condition, exception, value) do {   \
            if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {        \
                wstl::ErrorHandler::Error((exception));                         \
                return (value);                                                 \
            }                                                                   \
        } while(false)

        #define __WSTL_THROW__(exception) do {                  \
            wstl::ErrorHandler::Error((exception));             \
        } while(false)

        #define __WSTL_THROW_RETURN__(exception) do {           \
            wstl::ErrorHandler::Error((exception));             \
            return;                                             \
        } while(false)

        #define __WSTL_THROW_RETURNVALUE__(exception, value) do {   \
            wstl::ErrorHandler::Error((exception));                 \
            return (value);                                         \
        } while(false)
    #else
        #ifdef __WSTL_ASSERT_SUPPORT__
            #define __WSTL_ASSERT__(condition, exception) assert((condition))

            #define __WSTL_ASSERT_RETURN__(condition, exception) do {           \
                if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                    assert(false);                                              \
                    return;                                                     \
                }                                                               \
            } while(false)

            #define __WSTL_ASSERT_RETURNVALUE__(condition, exception, value) {  \
                if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ {    \
                    assert(false);                                              \
                    return (value);                                             \
                }                                                               \
            } while(false)

            #define __WSTL_THROW__(exception) do {  \
                assert(false);                      \
            } while(false)

            #define __WSTL_THROW_RETURN__(exception) do {   \
                assert(false);                              \
                return;                                     \
            } while(false)

            #define __WSTL_THROW_RETURNVALUE__(exception, value) do {   \
                assert(false);                                          \
                return (value);                                         \
            } while(false)
        #else
            #define __WSTL_ASSERT__(condition, exception)

            #define __WSTL_ASSERT_RETURN__(condition, exception) do {               \
                if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ return;  \
            } while(false)

            #define __WSTL_ASSERT_RETURNVALUE__(condition, exception, value) do {           \
                if(__WSTL_UNLIKELY_EXPR__(!(condition))) __WSTL_UNLIKELY__ return (value);  \
            } while(false)

            #define __WSTL_THROW__(exception)

            #define __WSTL_THROW_RETURN__(exception) do {   \
                return;                                     \
            } while(false)

            #define __WSTL_THROW_RETURNVALUE__(exception, value) do {   \
                return (value);                                         \
            } while(false)
        #endif
        
    #endif
#endif

// Additional defines

#ifdef __WSTL_CHECK_PUSHPOP__
    #define __WSTL_ASSERT_PUSHPOP_RETURN__(condition, exception) __WSTL_ASSERT_RETURN__(condition, exception)
#else
    #define __WSTL_ASSERT_PUSHPOP_RETURN__(condition, exception)
#endif

#ifdef __WSTL_CHECK_ITERATOR__
    #define __WSTL_ASSERT_ITERATOR_RETURNVALUE__(condition, exception, value) __WSTL_ASSERT_RETURNVALUE__(condition, exception, value)
#else
    #define __WSTL_ASSERT_ITERATOR_RETURNVALUE__(condition, exception, value)
#endif

#ifdef __WSTL_CHECK_INDEXOPERATOR__
    #define __WSTL_ASSERT_INDEXOPERATOR__(condition, exception) __WSTL_ASSERT__(condition, exception)
#else
    #define __WSTL_ASSERT_INDEXOPERATOR__(condition, exception)
#endif

#ifdef __WSTL_CHECK_EXTRA__
    #define __WSTL_ASSERT_EXTRA__(condition, exception) __WSTL_ASSERT__(condition, exception)
#else
    #define __WSTL_ASSERT_EXTRA__(condition, exception)
#endif

#endif
