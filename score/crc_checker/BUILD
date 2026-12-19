load("@score_docs_as_code//:docs.bzl", "docs_bundle")


load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
cc_library(
    name = "crc_checker",
    srcs = ["src/crc_checker.cpp"],
    hdrs = ["src/crc_checker.hpp"],
    visibility = ["//visibility:public"],
)

cc_test(
    name = "crc_checker_unit_tests",
    size = "small",
    srcs = ["src/crc_checker_test.cpp"],
    deps = [":crc_checker", "@googletest//:gtest_main"],
)

docs_bundle(
    name = "docs",
    code_targets = [":crc_checker"],          # scanned for // req-Id: links
    primary_need_id = "comp__crc_checker",    # must match your `.. comp::` id
    source_dir = "docs",
    visibility = ["//visibility:public"],
)
