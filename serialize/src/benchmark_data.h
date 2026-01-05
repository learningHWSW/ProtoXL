#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

struct RawData_SubMessage;
struct RawData_Product;

struct RawData_SubMessage {
    int32_t sub_id;
    std::string sub_name;
};

struct RawData_Product {
    std::vector<RawData_SubMessage> f1;
};

RawData_SubMessage prepare_SubMessage_data();
RawData_Product prepare_Product_data();

inline RawData_SubMessage prepare_SubMessage_data() {
    RawData_SubMessage data;
    // Field: sub_id (int32)
    data.sub_id = 1234;
    // Field: sub_name (string)
    data.sub_name = "abcd";
    return data;
}

inline RawData_Product prepare_Product_data() {
    RawData_Product data;
    // Field: f1 (SubMessage)
    data.f1.push_back(prepare_SubMessage_data());
    data.f1.push_back(prepare_SubMessage_data());
    data.f1.push_back(prepare_SubMessage_data());
    data.f1.push_back(prepare_SubMessage_data());
    return data;
}
