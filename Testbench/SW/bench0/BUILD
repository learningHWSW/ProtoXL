package(default_visibility = ["//visibility:public"])

load("@rules_cc//cc:defs.bzl", "cc_binary")
load("@rules_proto//proto:defs.bzl", "proto_library")
load("@protobuf//bazel:cc_proto_library.bzl", "cc_proto_library")

# 1) benchmark.proto -> C++
proto_library(
    name = "benchmark_proto_srcs",
    srcs = ["benchmark.proto"],
)

cc_proto_library(
    name = "benchmark_proto",
    deps = [":benchmark_proto_srcs"],
)

# 2) benchmark.cc + benchmark.inc build
cc_binary(
    name = "benchmark_main",
    srcs = [
        "benchmark.cc",
        "benchmark_omp.inc",
    ],
    deps = [
        ":benchmark_proto",
        "@protobuf//:protobuf",
    ],
    
    copts = [
        "-O3",
        "-g",
        "-fopenmp", 
    ],
    linkopts = [
        "-fopenmp",
    ],
)
