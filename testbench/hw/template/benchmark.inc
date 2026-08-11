// ============================================================================
// ProtoXL Benchmark Data Setter & CPU Reference Baseline (benchmark.inc)
// ============================================================================
//
// [Overview]
// This file defines C++ functions that instantiate and populate Protobuf message
// objects. The ProtoXL runtime engine (RuntimeIncParser) parses the _Reserve_F1 
// and _Set_F1 routines in this file to initialize Raw Data fed into the FPGA 
// PIR (Protobuf Intermediate Representation) buffer.
//
// [Required Function Signatures per Message (e.g., 'M1')]
//   1. M1_Create_F1(...)      : Message object creation / initialization hook (Not Required for HW)
//   2. M1_Reserve_F1(...)     : Pre-allocation for repeated fields (mutable_field()->Reserve(N)) (Only required for HW)
//   3. M1_Set_F1(...)         : Field value setter (set_field(), add_field(), mutable_field()) (Only required for HW)
//   4. M1_Serialize_F1(...)   : Standard C++ Protobuf serialization hook (Not Required for HW)
//   5. M1_Deserialize_F1(...) : Standard C++ Protobuf deserialization hook (Not Required for HW)
//   6. M1_Get_F1(...)         : (Optional) Data field read hook (Not Required for HW)
//   7. M1_Destroy_F1(...)     : (Optional) Message cleanup hook (Not Required for HW)
//
// ============================================================================

#include <vector>
#include <string>
#include <cstdint>

// ----------------------------------------------------------------------------
// Message: M1
// ----------------------------------------------------------------------------

int M1_Create_F1(M1* message, M1* other_message, std::string* serialized) {
  return 0;
}

// ----------------------------------------------------------------------------
// M1_Reserve_F1: Pre-allocate capacity for repeated fields
// Used to prevent vector reallocation overhead during runtime population.
// ----------------------------------------------------------------------------
int M1_Reserve_F1(M1* message, M1* other_message, std::string* serialized) {
  message->mutable_values()->Reserve(5);
  message->mutable_tags()->Reserve(3);
  return 0;
}

// ----------------------------------------------------------------------------
// M1_Set_F1: Populate input data for benchmark testing
// ----------------------------------------------------------------------------
int M1_Set_F1(M1* message, M1* other_message, std::string* serialized) {
  // 1. Scalar fields
  message->set_id(1001);
  message->set_name("ProtoXL_Template_Dataset");
  message->set_score(98.5);
  message->set_is_valid(true);

  // 2. Nested Enum field (declared inside M1)
  message->set_status(M1::STATUS_ACTIVE);

  // 3. Nested Submessage field (declared inside M1)
  M1::SubMessage* sub = message->mutable_sub_info();
  sub->set_sub_id(42);
  sub->set_sub_name("Embedded_Sub_Module");

  // 4. Repeated primitive field
  message->add_values(10);
  message->add_values(20);
  message->add_values(30);

  // 5. Repeated string field
  message->add_tags("cxl");
  message->add_tags("fpga");
  message->add_tags("protobuf");

  return 0;
}

int M1_Serialize_F1(M1* message, M1* other_message, std::string* serialized) {
  message->SerializeToString(serialized);
  return 0;
}

int M1_Deserialize_F1(M1* message, M1* other_message, std::string* serialized) {
  other_message->ParseFromString(*serialized);
  return 0;
}

int M1_Get_F1(M1* message, M1* other_message, std::string* serialized) {
  return 0;
}

int M1_Destroy_F1(M1* message, M1* other_message, std::string* serialized) {
  return 0;
}
