/********************************************************************************
 * Copyright (c) 2026 Contributors to the Eclipse Foundation
 *
 * See the NOTICE file(s) distributed with this work for additional
 * information regarding copyright ownership.
 *
 * This program and the accompanying materials are made available under the
 * terms of the Apache License Version 2.0 which is available at
 * https://www.apache.org/licenses/LICENSE-2.0
 *
 * SPDX-License-Identifier: Apache-2.0
 ********************************************************************************/

// Unit tests: implementation details and edge cases (not requirement-linked).

#include "score/crc_checker/src/crc_checker.hpp"

#include <gtest/gtest.h>

#include <array>
#include <vector>

namespace score {
namespace crc_checker {
namespace {

TEST(CrcCheckerUnitTest, EmptyBufferGivesZero) {
    const std::uint8_t dummy = 0U;
    EXPECT_EQ(ComputeCrc32(&dummy, 0U), 0x00000000U);
}

TEST(CrcCheckerUnitTest, NullptrGivesZero) {
    EXPECT_EQ(ComputeCrc32(nullptr, 0U), 0x00000000U);
}

TEST(CrcCheckerUnitTest, SingleZeroByte) {
    const std::array<std::uint8_t, 1U> data{0x00U};
    EXPECT_EQ(ComputeCrc32(data.data(), data.size()), 0xD202EF8DU);
}

TEST(CrcCheckerUnitTest, AllOnes32Bytes) {
    const std::vector<std::uint8_t> data(32U, 0xFFU);
    EXPECT_EQ(ComputeCrc32(data.data(), data.size()), 0xFF6CAB0BU);
}

}  // namespace
}  // namespace crc_checker
}  // namespace score
