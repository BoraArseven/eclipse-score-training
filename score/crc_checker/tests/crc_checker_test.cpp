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

// Component integration tests: requirement-based, linked to comp_req via RecordProperty.

#include "score/crc_checker/src/crc_checker.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cstring>

namespace score {
namespace crc_checker {
namespace {

const std::array<std::uint8_t, 9U> kCheckInput{'1', '2', '3', '4', '5', '6', '7', '8', '9'};

TEST(CrcCheckerTest, ComputeMatchesStandardCheckValue) {
    RecordProperty("FullyVerifies", "comp_req__crc_checker__compute");
    RecordProperty("TestType", "requirements-based");
    RecordProperty("DerivationTechnique", "requirements-analysis");
    RecordProperty("Description", "CRC-32 of '123456789' equals the standard check value 0xCBF43926.");

    EXPECT_EQ(ComputeCrc32(kCheckInput.data(), kCheckInput.size()), kCheckValue);
}

TEST(CrcCheckerTest, VerifyAcceptsCorrectAndRejectsCorrupted) {
    RecordProperty("FullyVerifies", "comp_req__crc_checker__verify");
    RecordProperty("TestType", "requirements-based");
    RecordProperty("DerivationTechnique", "requirements-analysis");
    RecordProperty("Description", "Verify accepts matching CRC, rejects single bit flip and null data.");

    EXPECT_TRUE(VerifyCrc32(kCheckInput.data(), kCheckInput.size(), kCheckValue));

    auto corrupted = kCheckInput;
    corrupted[4] ^= 0x01U;  // single bit flip
    EXPECT_FALSE(VerifyCrc32(corrupted.data(), corrupted.size(), kCheckValue));

    EXPECT_FALSE(VerifyCrc32(nullptr, 5U, kCheckValue));
}

TEST(CrcCheckerTest, SelfTestPasses) {
    RecordProperty("FullyVerifies", "comp_req__crc_checker__startup_selftest");
    RecordProperty("TestType", "requirements-based");
    RecordProperty("DerivationTechnique", "requirements-analysis");
    RecordProperty("Description", "Startup self-test returns true for a correct implementation.");

    EXPECT_TRUE(SelfTest());
}

}  // namespace
}  // namespace crc_checker
}  // namespace score
