// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#ifndef __WSTL_TEST_UTILS_HPP__
#define __WSTL_TEST_UTILS_HPP__

#include <iostream>
#include <algorithm>
#include <wstl/NullPointer.hpp>
#include <wstl/Iterator.hpp>


#ifndef __WSTL_CXX11__
namespace doctest {
    inline String toString(const wstl::NullPointerType&) {
        return "NullPointer";
    }
}

namespace wstl {
    inline std::ostream& operator<<(std::ostream& stream, const NullPointerType&) {
        return stream << "NullPointer";
    }
}

#define __TESTING_DECLTYPE__(x) __typeof__(x)
#else
#define __TESTING_DECLTYPE__(x) decltype(x)
#endif

template<typename T>
struct CustomForwardIterator {
    typedef typename std::iterator_traits<T>::difference_type difference_type;
    typedef std::forward_iterator_tag iterator_category;
    typedef typename std::iterator_traits<T>::reference reference;
    typedef typename std::iterator_traits<T>::pointer pointer;
    typedef typename std::iterator_traits<T>::value_type value_type;

    CustomForwardIterator() : m_Iterator() {}
    CustomForwardIterator(T iterator) : m_Iterator(iterator) {}

    template<typename U>
    CustomForwardIterator(const CustomForwardIterator<U>& other) : m_Iterator(T(other.GetIterator())) {}

    T GetIterator() const {
        return m_Iterator;
    }

    reference operator*() const {
        return *m_Iterator;
    }

    pointer operator->() const {
        return m_Iterator;
    }

    CustomForwardIterator& operator++() {
        ++m_Iterator;
        return *this;
    }

    CustomForwardIterator operator++(int) {
        CustomForwardIterator original(*this);
        ++m_Iterator;
        return original;
    }

private:
    T m_Iterator;

    template<typename U>
    friend bool operator==(const CustomForwardIterator<U>& a, const CustomForwardIterator<U>& b);
};

template<typename T>
bool operator==(const CustomForwardIterator<T>& a, const CustomForwardIterator<T>& b) {
    return a.m_Iterator == b.m_Iterator;
}

template<typename T>
bool operator!=(const CustomForwardIterator<T>& a, const CustomForwardIterator<T>& b) {
    return !(a == b);
}

template<typename T, size_t N>
void CopyArrays(const T (&source)[N], T (&destination)[N]) {
    for(size_t i = 0; i < N; ++i) destination[i] = source[i];
}

template <typename ForwardIterator, typename T>
void CustomIota(ForwardIterator first, ForwardIterator last, T value) {
    while (first != last) *first++ = value++;
}

template<typename C>
inline typename C::iterator BeginImpl(C& c) {
    return c.begin();
}

template<typename C>
inline typename C::const_iterator BeginImpl(const C& c) {
    return c.begin();
}

template<typename C>
inline typename C::const_iterator ConstBeginImpl(const C& c) {
    return c.cbegin();
}

template<typename C>
inline typename C::iterator EndImpl(C& c) {
    return c.end();
}

template<typename C>
inline typename C::const_iterator EndImpl(const C& c) {
    return c.end();
}

template<typename C>
inline typename C::const_iterator ConstEndImpl(const C& c) {
    return c.cend();
}

template<typename T, size_t N>
inline T* BeginImpl(T (&array)[N]) {
    return &array[0];
}

template<typename T, size_t N>
inline const T* BeginImpl(const T (&array)[N]) {
    return &array[0];
}

template<typename T, size_t N>
inline const T* ConstBeginImpl(const T (&array)[N]) {
    return &array[0];
}

template<typename T, size_t N>
inline T* EndImpl(T (&array)[N]) {
    return &array[N];
}

template<typename T, size_t N>
inline const T* EndImpl(const T (&array)[N]) {
    return &array[N];
}

template<typename T, size_t N>
inline const T* ConstEndImpl(const T (&array)[N]) {
    return &array[N];
}

struct NonDefaultConstructible {
    NonDefaultConstructible(int value) : Value(value) {}

    int Value;
};

struct ExplicitConstructible {
    explicit ExplicitConstructible() : Value(0) {}
    explicit ExplicitConstructible(int value) : Value(value) {}
    
    int Value;
};

struct NonTrivialData {
    NonTrivialData() : A(0), B(0) {}
    NonTrivialData(int a, int b) : A(a), B(b) {}

    int A;
    int B;
};

struct Dummy {};
struct Dummy2 {};

struct FakeInteger {
    int Value;
};

struct From {
    From(int x) : Value(x) {};

    int Value;
};

struct To {
    To(const From& from) : Value(from.Value) {};
    
    To& operator=(const From& from) {
        Value = from.Value;
        return *this;
    }

    int Value;
};

struct ToExplicit {
    explicit ToExplicit(const From& from) : Value(from.Value) {};
    
    ToExplicit& operator=(const From& from) {
        Value = from.Value;
        return *this;
    }

    int Value;
};

inline bool operator==(const NonTrivialData& a, const NonTrivialData& b) {
    return a.A == b.A && a.B == b.B;
}

inline bool operator!=(const NonTrivialData& a, const NonTrivialData& b) {
    return !(a == b);
}

inline bool operator<(const NonTrivialData& a, const NonTrivialData& b) {
    return a.A < b.A || (a.A == b.A && a.B < b.B);
}

inline bool operator>(const NonTrivialData& a, const NonTrivialData& b) {
    return b < a;
}

inline bool operator<=(const NonTrivialData& a, const NonTrivialData& b) {
    return !(b < a);
}

inline bool operator>=(const NonTrivialData& a, const NonTrivialData& b) {
    return !(a < b);
}

#ifdef __WSTL_CXX11__
template<typename T>
struct MovableData {
    MovableData() : Value(), Valid(true) {}

    explicit MovableData(const T& value) : Value(value), Valid(true) {}
    explicit MovableData(T&& value) : Value(std::move(value)), Valid(true) {}

    MovableData(MovableData&& other) noexcept : Value(std::move(other.Value)), Valid(true) {
        other.Valid = false;
    }

    template<typename U>
    MovableData(MovableData<U>&& other) noexcept : Value(std::move(other.Value)), Valid(true) {
        other.Valid = false;
    }

    MovableData(const MovableData&& other) noexcept : Value(std::move(other.Value)), Valid(true) {
        other.Valid = false;
    }

    template<typename U>
    MovableData(const MovableData<U>&& other) noexcept : Value(std::move(other.Value)), Valid(true) {
        other.Valid = false;
    }

    virtual ~MovableData() {
        Valid = false;
    }

    MovableData& operator=(MovableData&& other) noexcept {
        Value = std::move(other.Value);
        Valid = true;

        other.Valid = false;
        return *this;
    }

    bool operator<(const MovableData& other) const {
        return Value < other.Value;
    }

    bool operator>(const MovableData& other) const {
        return other.Value < Value;
    }

    bool operator<=(const MovableData& other) const {
        return !(other.Value < Value);
    }

    bool operator>=(const MovableData& other) const {
        return !(Value < other.Value);
    }

    operator bool() const {
        return Valid;
    }

    T Value;
    mutable bool Valid;

private:
    MovableData(const MovableData&) = delete;
    MovableData& operator=(const MovableData&) = delete;
};

template<typename T>
bool operator==(const MovableData<T>& a, const MovableData<T>& b) {
    return a.Value == b.Value;
}

template<typename T>
bool operator!=(const MovableData<T>& a, const MovableData<T>& b) {
    return !(a == b);
}

#endif

struct InputIterator : wstl::Iterator<wstl::InputIteratorTag, int> {};
struct OutputIterator : wstl::Iterator<wstl::OutputIteratorTag, int> {};

template<typename T>
struct ForwardIterator : wstl::Iterator<wstl::ForwardIteratorTag, T> {
    ForwardIterator() : Ptr(__WSTL_NULLPTR__) {}
    ForwardIterator(T* ptr) : Ptr(ptr) {}
    ForwardIterator(const ForwardIterator& other) : Ptr(other.Ptr) {}

    template<typename U>
    ForwardIterator(const ForwardIterator<U>& other) : Ptr(reinterpret_cast<T*>(other.Ptr)) {}

    ForwardIterator& operator=(const ForwardIterator& other) {
        Ptr = other.Ptr;
        return *this;
    }

    ForwardIterator& operator=(T* ptr) {
        Ptr = ptr;
        return *this;
    }

    T& operator*() const {
        return *Ptr;
    }

    T* operator->() const {
        return Ptr;
    }

    ForwardIterator& operator++() {
        ++Ptr;
        return *this;
    }

    ForwardIterator operator++(int) {
        T* temp = Ptr;
        ++Ptr;
        return ForwardIterator(temp);
    }

    operator T*() const {
        return Ptr;
    }

    T* Ptr;
};

template<typename T>
bool operator==(const ForwardIterator<T>& a, const ForwardIterator<T>& b) {
    return a.Ptr == b.Ptr;
}

template<typename T>
bool operator!=(const ForwardIterator<T>& a, const ForwardIterator<T>& b) {
    return !(a == b);
}

template<typename T>
struct BidirectionalIterator : wstl::Iterator<wstl::BidirectionalIteratorTag, T> {
    BidirectionalIterator() : Ptr(__WSTL_NULLPTR__) {}
    BidirectionalIterator(T* ptr) : Ptr(ptr) {}
    BidirectionalIterator(const BidirectionalIterator& other) : Ptr(other.Ptr) {}

    template<typename U>
    BidirectionalIterator(const BidirectionalIterator<U>& other) : Ptr(reinterpret_cast<T*>(other.Ptr)) {}

    BidirectionalIterator& operator=(const BidirectionalIterator& other) {
        Ptr = other.Ptr;
        return *this;
    }

    BidirectionalIterator& operator=(T* ptr) {
        Ptr = ptr;
        return *this;
    }

    T& operator*() const {
        return *Ptr;
    }

    T* operator->() const {
        return Ptr;
    }

    BidirectionalIterator& operator++() {
        ++Ptr;
        return *this;
    }

    BidirectionalIterator operator++(int) {
        T* temp = Ptr;
        ++Ptr;
        return BidirectionalIterator(temp);
    }

    BidirectionalIterator& operator--() {
        --Ptr;
        return *this;
    }

    BidirectionalIterator operator--(int) {
        T* temp = Ptr;
        --Ptr;
        return BidirectionalIterator(temp);
    }

    operator T*() const {
        return Ptr;
    }

    T* Ptr;
};

template<typename T>
struct RandomAccessIterator : wstl::Iterator<wstl::RandomAccessIteratorTag, T> {
    RandomAccessIterator() : Ptr(__WSTL_NULLPTR__) {}
    RandomAccessIterator(T* ptr) : Ptr(ptr) {}
    RandomAccessIterator(const RandomAccessIterator& other) : Ptr(other.Ptr) {}

    template<typename U>
    RandomAccessIterator(const RandomAccessIterator<U>& other) : Ptr(reinterpret_cast<T*>(other.Ptr)) {}

    RandomAccessIterator& operator=(const RandomAccessIterator& other) {
        Ptr = other.Ptr;
        return *this;
    }

    RandomAccessIterator& operator=(T* ptr) {
        Ptr = ptr;
        return *this;
    }

    T& operator*() const {
        return *Ptr;
    }

    T* operator->() const {
        return Ptr;
    }

    RandomAccessIterator& operator++() {
        ++Ptr;
        return *this;
    }

    RandomAccessIterator operator++(int) {
        T* temp = Ptr;
        ++Ptr;
        return RandomAccessIterator(temp);
    }

    RandomAccessIterator& operator--() {
        --Ptr;
        return *this;
    }

    RandomAccessIterator operator--(int) {
        T* temp = Ptr;
        --Ptr;
        return RandomAccessIterator(temp);
    }

    RandomAccessIterator operator+=(int count) {
        Ptr += count;
        return *this;
    }

    RandomAccessIterator operator-=(int count) {
        Ptr -= count;
        return *this;
    }

    operator T*() const {
        return Ptr;
    }

    T* Ptr;
};

template<typename T>
ptrdiff_t operator-(const RandomAccessIterator<T>& a, const RandomAccessIterator<T>& b) {
    return a.Ptr - b.Ptr;
}
#endif
