
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

class FPGA_Friendly_Product {
public:
 std::vector<uint8_t> flat_buf;

 static constexpr size_t HDR = 32;

 static constexpr size_t kNumFields = 2;
 FPGA_Friendly_Product() {
  size_t total_size = HDR;
  total_size += 1000; // header for f1, payload length dynamic, aligned in set_
  flat_buf.resize(total_size); // initialization skipped; set_ will handle padding
 }

size_t tmp_off = HDR;
 void set_f1(const std::string &s) {
  size_t ro = tmp_off;
  flat_buf[ro + 0] = 1; // present flag
  flat_buf[ro + 1] = 2; // length-delimited
  flat_buf[ro + 2] = 0; // varint_type unused
  uint16_t field_num = 1;
  memcpy(&flat_buf[ro + 3], &field_num, sizeof(field_num));
  uint16_t len = static_cast<uint16_t>(s.size());
  memcpy(&flat_buf[ro + 5], &len, sizeof(len));

  // --- generalized 8 + N*16 alignment ---
  size_t payload_len_aligned = 8 + ((len > 8 ? (len - 8 + 15) / 16 : 0) * 16);

  memcpy(&flat_buf[ro + 8], s.data(), len);
  if (payload_len_aligned > len)
      memset(&flat_buf[ro + 8 + len], 0, payload_len_aligned - len);

  tmp_off += 8 + payload_len_aligned; // header 8B + aligned payload
 }

 const std::vector<uint8_t>& buffer() const { return flat_buf; }
};
