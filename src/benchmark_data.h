#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

struct RawData_Product {
    std::vector<int64_t> f1;
    std::vector<int64_t> f2;
};

inline RawData_Product prepare_benchmark_data() {
    RawData_Product data;

    // Repeated f1 (2 items)
    data.f1.push_back(1234);
    data.f1.push_back(5678);

    // Repeated f2 (2 items)
    data.f2.push_back(1234);
    data.f2.push_back(5678);


    return data;
}
