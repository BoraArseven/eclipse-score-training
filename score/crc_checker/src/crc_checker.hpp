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

#ifndef SCORE_CRC_CHECKER_CRC_CHECKER_HPP_
#define SCORE_CRC_CHECKER_CRC_CHECKER_HPP_

#include <cstddef>
#include <cstdint>

namespace score {
namespace crc_checker {

/// CRC-32 (IEEE 802.3): poly 0x04C11DB7 (reflected 0xEDB88320),
/// init 0xFFFFFFFF, reflected in/out, final XOR 0xFFFFFFFF.
/// Check value for ASCII "123456789" is 0xCBF43926.
constexpr std::uint32_t kCheckValue = 0xCBF43926U;

/// Computes the CRC-32 of a buffer. Returns 0 for (nullptr, 0).
/// Precondition: data != nullptr if length > 0.
std::uint32_t ComputeCrc32(const std::uint8_t* data, std::size_t length) noexcept;

/// Returns true if the computed CRC of data equals expected_crc.
/// Returns false if data == nullptr and length > 0.
bool VerifyCrc32(const std::uint8_t* data, std::size_t length, std::uint32_t expected_crc) noexcept;

/// Startup self-test: checks the implementation against the standard check value.
bool SelfTest() noexcept;

}  // namespace crc_checker
}  // namespace score

#endif  // SCORE_CRC_CHECKER_CRC_CHECKER_HPP_
