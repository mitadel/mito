// -*- c++ -*-
//
// Copyright (c) 2020-2026, the MiTo Authors, all rights reserved
//

#include <gtest/gtest.h>
#include <mito/utilities.h>


using namespace mito::utilities;


TEST(Utilities, PadWithZeros)
{
    // test the utility to pad an int with leading zeros to a given width
    EXPECT_EQ(pad_with_zeros(42, 5), "00042");
    EXPECT_EQ(pad_with_zeros(123, 3), "123");
    EXPECT_EQ(pad_with_zeros(7, 2), "07");

    // test the utility to pad without leading zeros if the number is larger than the width
    EXPECT_EQ(pad_with_zeros(123456, 5), "123456");

    // test the utility to pad with leading zeros for negative numbers
    EXPECT_EQ(pad_with_zeros(-42, 5), "-00042");
}
