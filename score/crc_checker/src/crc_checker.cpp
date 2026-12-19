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

#include "score/crc_checker/src/crc_checker.hpp"

#include <array>

namespace score {
namespace crc_checker {
namespace {

constexpr std::uint32_t kReflectedPoly = 0xEDB88320U;

// Lookup table generated at compile time (no runtime init, no mutable state).
constexpr std::array<std::uint32_t, 256U> MakeTable() noexcept {
    std::array<std::uint32_t, 256U> table{};
    for (std::uint32_t i = 0U; i < 256U; ++i) {
        std::uint32_t crc = i;
        for (std::uint32_t bit = 0U; bit < 8U; ++bit) {
            crc = ((crc & 1U) != 0U) ? ((crc >> 1U) ^ kReflectedPoly) : (crc >> 1U);
        }
        table[i] = crc;
    }
    return table;
}

constexpr std::array<std::uint32_t, 256U> kTable = MakeTable();

}  // namespace

// req-Id: comp_req__crc_checker__compute
std::uint32_t ComputeCrc32(const std::uint8_t* data, std::size_t length) noexcept {
    if (data == nullptr) {
        return 0U;
    }
    std::uint32_t crc = 0xFFFFFFFFU;
    for (std::size_t i = 0U; i < length; ++i) {
        crc = (crc >> 8U) ^ kTable[(crc ^ data[i]) & 0xFFU];
    }
    return crc ^ 0xFFFFFFFFU;
}

// req-Id: comp_req__crc_checker__verify
bool VerifyCrc32(const std::uint8_t* data, std::size_t length, std::uint32_t expected_crc) noexcept {
    if ((data == nullptr) && (length > 0U)) {
        return false;
    }
    return ComputeCrc32(data, length) == expected_crc;
}

// req-Id: comp_req__crc_checker__startup_selftest
bool SelfTest() noexcept {
    constexpr std::array<std::uint8_t, 9U> kCheckInput{'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    return ComputeCrc32(kCheckInput.data(), kCheckInput.size()) == kCheckValue;
}

}  // namespace crc_checker
}  // namespace score
