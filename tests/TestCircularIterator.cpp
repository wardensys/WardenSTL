#include <doctest.h>
#include <wstl/CircularIterator.hpp>
#include <iterator>
#include "Utils.hpp"


TEST_SUITE("CircularIterator") {
    TEST_CASE("Default constructor") {
        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > it1;
        CHECK_EQ(size_t(wstl::Distance(it1.Begin(), it1.End())), 0U);
        CHECK_EQ(it1.Size(), 0U);

        wstl::CircularIterator<CustomForwardIterator<int*> > it2;
        CHECK_EQ(size_t(wstl::Distance(it2.Begin(), it2.End())), 0U);
        CHECK_EQ(it2.Size(), 0U);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > it3;
        CHECK_EQ(size_t(wstl::Distance(it3.Begin(), it3.End())), 0U);
        CHECK_EQ(it3.Size(), 0U);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > it4;
        CHECK_EQ(size_t(wstl::Distance(it4.Begin(), it4.End())), 0U);
        CHECK_EQ(it4.Size(), 0U);

        // The following lines should fail with a compilation error
        // wstl::CircularIterator<InputIterator> err1;
        // wstl::CircularIterator<OutputIterator> err2;
    }

    TEST_CASE("Iterator constructor") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > it1(data, data + 6);
        CHECK_EQ(size_t(wstl::Distance(it1.Begin(), it1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it1, data[0]);
        
        wstl::CircularIterator<CustomForwardIterator<int*> > it2(data, data + 6);
        CHECK_EQ(size_t(wstl::Distance(it2.Begin(), it2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it2, data[0]);

        // with start
        wstl::CircularIterator<ForwardIterator<int> > it3(data, data + 6, data + 2);
        CHECK_EQ(size_t(wstl::Distance(it3.Begin(), it3.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it3.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it3, data[2]);
        
        wstl::CircularIterator<CustomForwardIterator<int*> > it4(data, data + 6, data + 2);
        CHECK_EQ(size_t(wstl::Distance(it4.Begin(), it4.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it4.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it4, data[2]);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > it5(data, data + 6);
        CHECK_EQ(size_t(wstl::Distance(it5.Begin(), it5.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it5.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it5, data[0]);

        // with start
        wstl::CircularIterator<BidirectionalIterator<int> > it6(data, data + 6, data + 2);
        CHECK_EQ(size_t(wstl::Distance(it6.Begin(), it6.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it6.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it6, data[2]);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > it7(data, data + 6);
        CHECK_EQ(size_t(wstl::Distance(it7.Begin(), it7.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it7.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it7, data[0]);

        // with start
        wstl::CircularIterator<RandomAccessIterator<int> > it8(data, data + 6, data + 2);
        CHECK_EQ(size_t(wstl::Distance(it8.Begin(), it8.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(it8.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*it8, data[2]);

        // The following lines should fail with a compilation error
        // wstl::CircularIterator<InputIterator> err1(InputIterator(), InputIterator());
        // wstl::CircularIterator<OutputIterator> err2(OutputIterator(), OutputIterator());
        // wstl::CircularIterator<InputIterator> err3(InputIterator(), InputIterator(), InputIterator());
        // wstl::CircularIterator<OutputIterator> err4(OutputIterator(), OutputIterator(), OutputIterator());
    }

    TEST_CASE("Copy constructor") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > sfit1(data, data + 6);
        wstl::CircularIterator<ForwardIterator<int> > fit1(sfit1);
        wstl::CircularIterator<ForwardIterator<unsigned int> > fit2(sfit1);
        
        CHECK_EQ(size_t(wstl::Distance(fit1.Begin(), fit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit1, data[0]);

        CHECK_EQ(size_t(wstl::Distance(fit2.Begin(), fit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit2, data[0]);
        
        wstl::CircularIterator<CustomForwardIterator<int*> > sfit2(data, data + 6);
        wstl::CircularIterator<CustomForwardIterator<int*> > fit3(sfit2);
        wstl::CircularIterator<CustomForwardIterator<unsigned int*> > fit4(sfit2);

        CHECK_EQ(size_t(wstl::Distance(fit3.Begin(), fit3.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit3.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit3, data[0]);

        CHECK_EQ(size_t(wstl::Distance(fit4.Begin(), fit4.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit4.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit4, data[0]);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > sbit(data, data + 6);
        wstl::CircularIterator<BidirectionalIterator<int> > bit1(sbit);
        wstl::CircularIterator<BidirectionalIterator<unsigned int> > bit2(sbit);

        CHECK_EQ(size_t(wstl::Distance(bit1.Begin(), bit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(bit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*bit1, data[0]);

        CHECK_EQ(size_t(wstl::Distance(bit2.Begin(), bit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(bit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*bit2, data[0]);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > srit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit1(srit);
        wstl::CircularIterator<RandomAccessIterator<int> > rit2(srit);

        CHECK_EQ(size_t(wstl::Distance(rit1.Begin(), rit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(rit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*rit1, data[0]);

        CHECK_EQ(size_t(wstl::Distance(rit2.Begin(), rit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(rit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*rit2, data[0]);
    }

    TEST_CASE("Copy assignment operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > sfit1(data, data + 6);
        wstl::CircularIterator<ForwardIterator<int> > fit1;
        wstl::CircularIterator<ForwardIterator<unsigned int> > fit2;

        fit1 = sfit1;
        
        CHECK_EQ(size_t(wstl::Distance(fit1.Begin(), fit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit1, data[0]);

        fit2 = sfit1;

        CHECK_EQ(size_t(wstl::Distance(fit2.Begin(), fit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit2, data[0]);
        
        wstl::CircularIterator<CustomForwardIterator<int*> > sfit2(data, data + 6);
        wstl::CircularIterator<CustomForwardIterator<int*> > fit3;
        wstl::CircularIterator<CustomForwardIterator<unsigned int*> > fit4;

        fit3 = sfit2;

        CHECK_EQ(size_t(wstl::Distance(fit3.Begin(), fit3.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit3.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit3, data[0]);

        fit4 = sfit2;

        CHECK_EQ(size_t(wstl::Distance(fit4.Begin(), fit4.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(fit4.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*fit4, data[0]);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > sbit(data, data + 6);
        wstl::CircularIterator<BidirectionalIterator<int> > bit1;
        wstl::CircularIterator<BidirectionalIterator<unsigned int> > bit2;

        bit1 = sbit;

        CHECK_EQ(size_t(wstl::Distance(bit1.Begin(), bit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(bit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*bit1, data[0]);

        bit2 = sbit;

        CHECK_EQ(size_t(wstl::Distance(bit2.Begin(), bit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(bit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*bit2, data[0]);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > srit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit1;
        wstl::CircularIterator<RandomAccessIterator<int> > rit2;

        rit1 = srit;

        CHECK_EQ(size_t(wstl::Distance(rit1.Begin(), rit1.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(rit1.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*rit1, data[0]);

        rit2 = srit;

        CHECK_EQ(size_t(wstl::Distance(rit2.Begin(), rit2.End())), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(rit2.Size(), WSTL_ARRAY_SIZE(data));
        CHECK_EQ(*rit2, data[0]);
    }

    TEST_CASE("Begin") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit(data + 1, data + 6);
        CHECK_EQ(fit.Begin().Ptr, data + 1);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data + 1, data + 6);
        CHECK_EQ(bit.Begin().Ptr, data + 1);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data + 1, data + 6);
        CHECK_EQ(rit.Begin().Ptr, data + 1);
    }

    TEST_CASE("End") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit(data + 1, data + 5);
        CHECK_EQ(fit.End().Ptr, data + 5);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data + 1, data + 5);
        CHECK_EQ(bit.End().Ptr, data + 5);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data + 1, data + 5);
        CHECK_EQ(rit.End().Ptr, data + 5);
    }

    TEST_CASE("Size") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit(data + 1, data + 5);
        CHECK_EQ(fit.Size(), 4);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data + 1, data + 5);
        CHECK_EQ(bit.Size(), 4);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data + 1, data + 5);
        CHECK_EQ(rit.Size(), 4);
    }

    TEST_CASE("Empty") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit1(data + 1, data + 5);
        CHECK_FALSE(fit1.Empty());

        wstl::CircularIterator<ForwardIterator<int> > fit2(data + 5, data + 5);
        CHECK(fit2.Empty());

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit1(data + 1, data + 5);
        CHECK_FALSE(bit1.Empty());

        wstl::CircularIterator<BidirectionalIterator<int> > bit2(data + 5, data + 5);
        CHECK(bit2.Empty());

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit1(data + 1, data + 5);
        CHECK_FALSE(rit1.Empty());

        wstl::CircularIterator<RandomAccessIterator<int> > rit2(data + 5, data + 5);
        CHECK(rit2.Empty());
    }

    TEST_CASE("Dereference operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit(data + 1, data + 5);
        CHECK_EQ(*fit, 2);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data + 2, data + 5);
        CHECK_EQ(*bit, 3);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data + 3, data + 5);
        CHECK_EQ(*rit, 4);
    }

    TEST_CASE("Arrow operator") {
        NonTrivialData data[] = {NonTrivialData(1, 2), NonTrivialData(3, 4), NonTrivialData(5, 6)};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<NonTrivialData> > fit(data + 1, data + 3);
        CHECK_EQ(fit->A, 3);
        CHECK_EQ(fit->B, 4);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<NonTrivialData> > bit(data + 2, data + 3);
        CHECK_EQ(bit->A, 5);
        CHECK_EQ(bit->B, 6);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<NonTrivialData> > rit(data, data + 3);
        CHECK_EQ(rit->A, 1);
        CHECK_EQ(rit->B, 2);
    }

    TEST_CASE("Current") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // Forward iterator
        wstl::CircularIterator<ForwardIterator<int> > fit(data, data + 6, data + 2);
        CHECK_EQ(fit.Current(), data + 2);

        // Bidirectional iterator
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data, data + 6, data + 4);
        CHECK_EQ(bit.Current(), data + 4);

        // Random-access iterator
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data, data + 6, data + 3);
        CHECK_EQ(rit.Current(), data + 3);
    }

    TEST_CASE("Pre-increment") {
        int data[] = {1, 2, 3, 4, 5, 6};

        wstl::CircularIterator<ForwardIterator<int> > fit1(data, data + 6);
        wstl::CircularIterator<CustomForwardIterator<int*> > fit2(data, data + 6);
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data, data + 6);

        for(size_t i = 0; i < 20; ++i) {
            CHECK_EQ(*++fit1, data[(i + 1) % 6]);
            CHECK_EQ(*++fit2, data[(i + 1) % 6]);
            CHECK_EQ(*++bit, data[(i + 1) % 6]);
            CHECK_EQ(*++rit, data[(i + 1) % 6]);
        }
    }

    TEST_CASE("Post-increment") {
        int data[] = {1, 2, 3, 4, 5, 6};

        wstl::CircularIterator<ForwardIterator<int> > fit1(data, data + 6);
        wstl::CircularIterator<CustomForwardIterator<int*> > fit2(data, data + 6);
        wstl::CircularIterator<BidirectionalIterator<int> > bit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data, data + 6);

        for(size_t i = 0; i < 20; ++i) {
            CHECK_EQ(*fit1++, data[i % 6]);
            CHECK_EQ(*fit1, data[(i + 1) % 6]);

            CHECK_EQ(*fit2++, data[i % 6]);
            CHECK_EQ(*fit2, data[(i + 1) % 6]);

            CHECK_EQ(*bit++, data[i % 6]);
            CHECK_EQ(*bit, data[(i + 1) % 6]);

            CHECK_EQ(*rit++, data[i % 6]);
            CHECK_EQ(*rit, data[(i + 1) % 6]);
        }
    }

    TEST_CASE("Pre-decrement") {
        int data[] = {1, 2, 3, 4, 5, 6};
        const int expected[] = {6, 5, 4, 3, 2, 1};

        wstl::CircularIterator<BidirectionalIterator<int> > bit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data, data + 6);

        for(int i = 0; i < 10; ++i) {
            CHECK_EQ(*--bit, expected[i % 6]);
            CHECK_EQ(*--rit, expected[i % 6]);
        }

        // The following lines should fail with a compilation error
        // wstl::CircularIterator<ForwardIterator<int> > fit1(data, data + 6);
        // wstl::CircularIterator<CustomForwardIterator<int*> > fit2(data, data + 6);
        // --fit1;
        // --fit2;
    }

    TEST_CASE("Post-decrement") {
        int data[] = {1, 2, 3, 4, 5, 6};
        const int expected[] = {1, 6, 5, 4, 3, 2};

        wstl::CircularIterator<BidirectionalIterator<int> > bit(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > rit(data, data + 6);

        for(size_t i = 0; i < 20; ++i) {
            CHECK_EQ(*bit--, expected[i % 6]);
            CHECK_EQ(*bit, expected[(i + 1) % 6]);

            CHECK_EQ(*rit--, expected[i % 6]);
            CHECK_EQ(*rit, expected[(i + 1) % 6]);
        }

        // The following lines should fail with a compilation error
        // wstl::CircularIterator<ForwardIterator<int> > fit1(data, data + 6);
        // wstl::CircularIterator<CustomForwardIterator<int*> > fit2(data, data + 6);
        // fit1--;
        // fit2--;
    }

    TEST_CASE("Addition assign operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // positive step
        for(ptrdiff_t step = 1; step < 12; ++step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6);

            for(size_t i = 0; i < 12; i += static_cast<size_t>(step)) {
                CHECK_EQ(*it, data[i % 6]);
                it += step;
            }
        }

        // Negative step
        for (ptrdiff_t step = -1; step > -12; --step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6, data + 5);

            for (size_t i = 0; i < 12; i += static_cast<size_t>(-step)) {
                CHECK_EQ(*it, data[5 - (i % 6)]);
                it += step;
            }
        }
    }

    TEST_CASE("Subtraction assign operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // positive step
        for(ptrdiff_t step = 1; step < 12; ++step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6, data + 5);

            for(size_t i = 0; i < 12; i += static_cast<size_t>(-step)) {
                CHECK_EQ(*it, data[5 - (i % 6)]);
                it -= step;
            }
        }

        // Negative step
        for (ptrdiff_t step = -1; step > -12; --step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6);

            for (size_t i = 0; i < 12; i += static_cast<size_t>(step)) {
                CHECK_EQ(*it, data[i % 6]);
                it -= step;
            }
        }
    }

    TEST_CASE("Addition operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // positive step
        for(ptrdiff_t step = 1; step < 12; ++step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6);

            for(size_t i = 0; i < 12; i += static_cast<size_t>(step)) {
                CHECK_EQ(*(it + step), data[(i + static_cast<size_t>(step)) % 6]);
                CHECK_EQ(*(step + it), data[(i + static_cast<size_t>(step)) % 6]);
                CHECK_EQ(*it, data[i % 6]);
                it = it + step;
            }
        }

        // Negative step
        for (ptrdiff_t step = -1; step > -12; --step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6, data + 5);

            for (size_t i = 0; i < 12; i += static_cast<size_t>(-step)) {
                CHECK_EQ(*(it + step), data[5 - ((i - static_cast<size_t>(step)) % 6)]);
                CHECK_EQ(*(step + it), data[5 - ((i - static_cast<size_t>(step)) % 6)]);
                CHECK_EQ(*it, data[5 - (i % 6)]);
                it = it + step;
            }
        }
    }

    TEST_CASE("Subtraction operator") {
        int data[] = {1, 2, 3, 4, 5, 6};

        // positive step
        for(ptrdiff_t step = 1; step < 12; ++step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6, data + 5);

            for(size_t i = 0; i < 12; i += static_cast<size_t>(-step)) {
                CHECK_EQ(*it, data[5 - (i % 6)]);
                it = it - step;
            }
        }

        // Negative step
        for (ptrdiff_t step = -1; step > -12; --step) {
            wstl::CircularIterator<RandomAccessIterator<int> > it(data, data + 6);

            for (size_t i = 0; i < 12; i += static_cast<size_t>(step)) {
                CHECK_EQ(*it, data[i % 6]);
                it = it - step;
            }
        }
    }

    TEST_CASE("Difference operator") {
        int data[] = {1, 2, 3, 4, 5, 6};
        wstl::CircularIterator<RandomAccessIterator<int> > it1(data, data + 6);
        wstl::CircularIterator<RandomAccessIterator<int> > it2(data, data + 6);

        for(size_t i = 0; i < 12; ++i, ++it2) {
            CHECK_EQ(it2 - it1, i % 6);
            CHECK_EQ(it1 - it2, -static_cast<int>(i % 6));
        }
    }

    TEST_CASE("Comparison operators") {
        int data[] = {1, 2, 3, 4, 5, 6};
        wstl::CircularIterator<RandomAccessIterator<int> > it1(data, data + 6, data + 4);
        wstl::CircularIterator<RandomAccessIterator<int> > it2(data, data + 6, data + 4);
        wstl::CircularIterator<RandomAccessIterator<int> > it3(data, data + 6, data + 5);

        CHECK(it1 == it2);
        CHECK(it2 == it1);
        CHECK_FALSE(it1 != it2);
        CHECK_FALSE(it2 != it1);
        CHECK_FALSE(it3 == it2);
        CHECK_FALSE(it2 == it3);
        CHECK(it3 != it2);
        CHECK(it2 != it3);

        CHECK(it1 == RandomAccessIterator<int>(data + 4));
        CHECK(RandomAccessIterator<int>(data + 4) == it1);
        CHECK_FALSE(it1 != RandomAccessIterator<int>(data + 4));
        CHECK_FALSE(RandomAccessIterator<int>(data + 4) != it1);
        CHECK_FALSE(it1 == RandomAccessIterator<int>(data + 5));
        CHECK_FALSE(RandomAccessIterator<int>(data + 5) == it1);
        CHECK(it1 != RandomAccessIterator<int>(data + 5));
        CHECK(RandomAccessIterator<int>(data + 5) != it1);
    }

    TEST_CASE("Traits and typedefs") {
        // Forward iterator
        typedef wstl::CircularIterator<ForwardIterator<int> > ForwardType;
        CHECK((wstl::IsSame<ForwardType::IteratorCategory, wstl::ForwardIteratorTag>::Value));
        CHECK((wstl::IsSame<ForwardType::ValueType, int>::Value));
        CHECK((wstl::IsSame<ForwardType::DifferenceType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<ForwardType::PointerType, int*>::Value));
        CHECK((wstl::IsSame<ForwardType::ReferenceType, int&>::Value));

        CHECK((wstl::IsSame<std::iterator_traits<ForwardType>::iterator_category, std::forward_iterator_tag>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<ForwardType>::value_type, int>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<ForwardType>::difference_type, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<ForwardType>::pointer, int*>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<ForwardType>::reference, int&>::Value));

        // Bidirectional iterator
        typedef wstl::CircularIterator<BidirectionalIterator<int> > BidirectionalType;
        CHECK((wstl::IsSame<BidirectionalType::IteratorCategory, wstl::BidirectionalIteratorTag>::Value));
        CHECK((wstl::IsSame<BidirectionalType::ValueType, int>::Value));
        CHECK((wstl::IsSame<BidirectionalType::DifferenceType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<BidirectionalType::PointerType, int*>::Value));
        CHECK((wstl::IsSame<BidirectionalType::ReferenceType, int&>::Value));

        CHECK((wstl::IsSame<std::iterator_traits<BidirectionalType>::iterator_category, std::bidirectional_iterator_tag>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<BidirectionalType>::value_type, int>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<BidirectionalType>::difference_type, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<BidirectionalType>::pointer, int*>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<BidirectionalType>::reference, int&>::Value));

        // Random-access iterator
        typedef wstl::CircularIterator<RandomAccessIterator<int> > RandomAccessType;
        CHECK((wstl::IsSame<RandomAccessType::IteratorCategory, wstl::RandomAccessIteratorTag>::Value));
        CHECK((wstl::IsSame<RandomAccessType::ValueType, int>::Value));
        CHECK((wstl::IsSame<RandomAccessType::DifferenceType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<RandomAccessType::PointerType, int*>::Value));
        CHECK((wstl::IsSame<RandomAccessType::ReferenceType, int&>::Value));

        CHECK((wstl::IsSame<std::iterator_traits<RandomAccessType>::iterator_category, std::random_access_iterator_tag>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<RandomAccessType>::value_type, int>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<RandomAccessType>::difference_type, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<RandomAccessType>::pointer, int*>::Value));
        CHECK((wstl::IsSame<std::iterator_traits<RandomAccessType>::reference, int&>::Value));
    }
}