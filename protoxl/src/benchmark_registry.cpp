// Activate resolve_enum() in runtime_inc_parser.h (defined in runtime_parser.h below)
#define RESOLVE_ENUM_AVAILABLE 1
#include "benchmark_registry.h"
#include "serialize.h"      
#include "benchmark_data.h" 
#include "fpga_wrappers.h"  
// runtime_parser.h MUST come after benchmark_data.h so RawData_* types are defined
// for build_table_generic<RawData_MXX> template specializations.
#include "runtime_parser.h"

// Bench0 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench0
void register_bench0(std::vector<Workload>& workloads) {
    std::string suite = "bench0";
    std::cout << "[INFO] Registering " << suite << " Workloads with Pointer Table Engine..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) { w.shadow_f17.shadow_f2.reserve_f3(1); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) { w.shadow_f17.shadow_f2.reserve_f3(1); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) { w.shadow_f17.shadow_f2.reserve_f3(1); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10_c0", 1, "M10_Set_F1",[](auto& w) {}, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10_c1", 1, "M10_Set_F1",[](auto& w) {}, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10_c2", 1, "M10_Set_F1",[](auto& w) {}, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c0", 1, "M15_Set_F1",[](auto& w) { w.shadow_f9.reserve_f3(1); }, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c1", 1, "M15_Set_F1",[](auto& w) { w.shadow_f9.reserve_f3(1); }, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c2", 1, "M15_Set_F1",[](auto& w) { w.shadow_f9.reserve_f3(1); }, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c0", 1, "M21_Set_F1",[](auto& w) { w.shadow_f5.reserve_f8(3); w.reserve_f13(1); }, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c1", 1, "M21_Set_F1",[](auto& w) { w.shadow_f5.reserve_f8(3); w.reserve_f13(1); }, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c2", 1, "M21_Set_F1",[](auto& w) { w.shadow_f5.reserve_f8(3); w.reserve_f13(1); }, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c0", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c1", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c2", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c0", 1, "M30_Set_F1",[](auto& w) { w.reserve_f7(1); w.shadow_f14.reserve_f4(1); }, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c1", 1, "M30_Set_F1",[](auto& w) { w.reserve_f7(1); w.shadow_f14.reserve_f4(1); }, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c2", 1, "M30_Set_F1",[](auto& w) { w.reserve_f7(1); w.shadow_f14.reserve_f4(1); }, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M36, FPGA_Friendly_M36>(suite, "M36_c0", 1, "M36_Set_F1",[](auto& w) {}, run_fill_M36, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M36>(table); }));
    workloads.push_back(create_workload<RawData_M36, FPGA_Friendly_M36>(suite, "M36_c1", 1, "M36_Set_F1",[](auto& w) {}, run_fill_M36, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M36>(table); }));
    workloads.push_back(create_workload<RawData_M36, FPGA_Friendly_M36>(suite, "M36_c2", 1, "M36_Set_F1",[](auto& w) {}, run_fill_M36, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M36>(table); }));
    workloads.push_back(create_workload<RawData_M42, FPGA_Friendly_M42>(suite, "M42_c0", 1, "M42_Set_F1",[](auto& w) { w.shadow_f7.reserve_f4(1); }, run_fill_M42, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M42>(table); }));
    workloads.push_back(create_workload<RawData_M42, FPGA_Friendly_M42>(suite, "M42_c1", 1, "M42_Set_F1",[](auto& w) { w.shadow_f7.reserve_f4(1); }, run_fill_M42, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M42>(table); }));
    workloads.push_back(create_workload<RawData_M42, FPGA_Friendly_M42>(suite, "M42_c2", 1, "M42_Set_F1",[](auto& w) { w.shadow_f7.reserve_f4(1); }, run_fill_M42, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M42>(table); }));
    workloads.push_back(create_workload<RawData_M48, FPGA_Friendly_M48>(suite, "M48_c0", 1, "M48_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(1); }, run_fill_M48, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M48>(table); }));
    workloads.push_back(create_workload<RawData_M48, FPGA_Friendly_M48>(suite, "M48_c1", 1, "M48_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(1); }, run_fill_M48, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M48>(table); }));
    workloads.push_back(create_workload<RawData_M48, FPGA_Friendly_M48>(suite, "M48_c2", 1, "M48_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(1); }, run_fill_M48, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M48>(table); }));
    workloads.push_back(create_workload<RawData_M52, FPGA_Friendly_M52>(suite, "M52_c0", 1, "M52_Set_F1",[](auto& w) {}, run_fill_M52, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M52>(table); }));
    workloads.push_back(create_workload<RawData_M52, FPGA_Friendly_M52>(suite, "M52_c1", 1, "M52_Set_F1",[](auto& w) {}, run_fill_M52, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M52>(table); }));
    workloads.push_back(create_workload<RawData_M52, FPGA_Friendly_M52>(suite, "M52_c2", 1, "M52_Set_F1",[](auto& w) {}, run_fill_M52, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M52>(table); }));
}
#else
void register_bench0(std::vector<Workload>& workloads) {}
#endif


// ---------------------------------------------------------
// Bench1 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench1
void register_bench1(std::vector<Workload>& workloads) {
    std::string suite = "bench1";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c0", 1, "M3_Set_F1",[](auto& w) {}, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c1", 1, "M3_Set_F1",[](auto& w) {}, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c2", 1, "M3_Set_F1",[](auto& w) {}, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5_c0", 1, "M5_Set_F1",[](auto& w) {}, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5_c1", 1, "M5_Set_F1",[](auto& w) {}, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5_c2", 1, "M5_Set_F1",[](auto& w) {}, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c0", 1, "M9_Set_F1",[](auto& w) { w.reserve_f1(1); w.shadow_f5.reserve_f1(9); w.shadow_f5.reserve_f2(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c1", 1, "M9_Set_F1",[](auto& w) { w.reserve_f1(1); w.shadow_f5.reserve_f1(9); w.shadow_f5.reserve_f2(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c2", 1, "M9_Set_F1",[](auto& w) { w.reserve_f1(1); w.shadow_f5.reserve_f1(9); w.shadow_f5.reserve_f2(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13_c0", 1, "M13_Set_F1",[](auto& w) {}, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13_c1", 1, "M13_Set_F1",[](auto& w) {}, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13_c2", 1, "M13_Set_F1",[](auto& w) {}, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c0", 1, "M15_Set_F1",[](auto& w) {}, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c1", 1, "M15_Set_F1",[](auto& w) {}, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15_c2", 1, "M15_Set_F1",[](auto& w) {}, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c0", 1, "M17_Set_F1",[](auto& w) { w.reserve_f4(5); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c1", 1, "M17_Set_F1",[](auto& w) { w.reserve_f4(5); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c2", 1, "M17_Set_F1",[](auto& w) { w.reserve_f4(5); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c0", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c1", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c2", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c0", 1, "M23_Set_F1",[](auto& w) {}, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c1", 1, "M23_Set_F1",[](auto& w) {}, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c2", 1, "M23_Set_F1",[](auto& w) {}, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c0", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c1", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c2", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
}
#else
void register_bench1(std::vector<Workload>& workloads) {}
#endif


// ---------------------------------------------------------
// Bench2 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench2
void register_bench2(std::vector<Workload>& workloads) {
    std::string suite = "bench2";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
     workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) { w.shadow_f2.reserve_f2(4); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.shadow_f3.shadow_f1.shadow_f2.shadow_f4.reserve_f9(3); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.reserve_f4(5); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
     workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) { w.shadow_f2.reserve_f2(4); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.shadow_f3.shadow_f1.shadow_f2.shadow_f4.reserve_f9(3); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.reserve_f4(5); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
     workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) { w.shadow_f2.reserve_f2(4); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.shadow_f3.shadow_f1.shadow_f2.shadow_f4.reserve_f9(3); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.reserve_f4(5); }, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c0", 1, "M35_Set_F1",[](auto& w) { w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f1.reserve_f7(5); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.reserve_f7(4); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f5(1); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f6(2); w.shadow_f13.shadow_f1.reserve_f1(10); }, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c1", 1, "M35_Set_F1",[](auto& w) { w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f1.reserve_f7(5); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.reserve_f7(4); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f5(1); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f6(2); w.shadow_f13.shadow_f1.reserve_f1(10); }, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c2", 1, "M35_Set_F1",[](auto& w) { w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f1.reserve_f7(5); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.reserve_f7(4); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f5(1); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f6(2); w.shadow_f13.shadow_f1.reserve_f1(10); }, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M68, FPGA_Friendly_M68>(suite, "M68_c0", 1, "M68_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(2); w.shadow_f11.shadow_f2.shadow_f2.reserve_f4(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f1.shadow_f1.shadow_f2.reserve_f7(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f6.shadow_f2.reserve_f4(1); w.shadow_f12.shadow_f2.shadow_f2.reserve_f1(3); w.reserve_f14(4); }, run_fill_M68, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M68>(table); }));
    workloads.push_back(create_workload<RawData_M68, FPGA_Friendly_M68>(suite, "M68_c1", 1, "M68_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(2); w.shadow_f11.shadow_f2.shadow_f2.reserve_f4(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f1.shadow_f1.shadow_f2.reserve_f7(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f6.shadow_f2.reserve_f4(1); w.shadow_f12.shadow_f2.shadow_f2.reserve_f1(3); w.reserve_f14(4); }, run_fill_M68, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M68>(table); }));
    workloads.push_back(create_workload<RawData_M68, FPGA_Friendly_M68>(suite, "M68_c2", 1, "M68_Set_F1",[](auto& w) { w.shadow_f6.reserve_f5(2); w.shadow_f11.shadow_f2.shadow_f2.reserve_f4(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f1.shadow_f1.shadow_f2.reserve_f7(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f6.shadow_f2.reserve_f4(1); w.shadow_f12.shadow_f2.shadow_f2.reserve_f1(3); w.reserve_f14(4); }, run_fill_M68, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M68>(table); }));
    workloads.push_back(create_workload<RawData_M104, FPGA_Friendly_M104>(suite, "M104_c0", 1, "M104_Set_F1",[](auto& w) { w.shadow_f2.reserve_f3(1); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f1(3); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f2(4); w.reserve_f6(62); }, run_fill_M104, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M104>(table); }));
    workloads.push_back(create_workload<RawData_M104, FPGA_Friendly_M104>(suite, "M104_c1", 1, "M104_Set_F1",[](auto& w) { w.shadow_f2.reserve_f3(1); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f1(3); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f2(4); w.reserve_f6(62); }, run_fill_M104, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M104>(table); }));
    workloads.push_back(create_workload<RawData_M104, FPGA_Friendly_M104>(suite, "M104_c2", 1, "M104_Set_F1",[](auto& w) { w.shadow_f2.reserve_f3(1); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f1(3); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f2(4); w.reserve_f6(62); }, run_fill_M104, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M104>(table); }));
    workloads.push_back(create_workload<RawData_M129, FPGA_Friendly_M129>(suite, "M129_c0", 1, "M129_Set_F1",[](auto& w) { w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.shadow_f2.shadow_f2.shadow_f2.reserve_f5(2); w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.reserve_f3(128); }, run_fill_M129, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M129>(table); }));
    workloads.push_back(create_workload<RawData_M129, FPGA_Friendly_M129>(suite, "M129_c1", 1, "M129_Set_F1",[](auto& w) { w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.shadow_f2.shadow_f2.shadow_f2.reserve_f5(2); w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.reserve_f3(128); }, run_fill_M129, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M129>(table); }));
    workloads.push_back(create_workload<RawData_M129, FPGA_Friendly_M129>(suite, "M129_c2", 1, "M129_Set_F1",[](auto& w) { w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.shadow_f2.shadow_f2.shadow_f2.reserve_f5(2); w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.reserve_f3(128); }, run_fill_M129, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M129>(table); }));
    workloads.push_back(create_workload<RawData_M163, FPGA_Friendly_M163>(suite, "M163_c0", 1, "M163_Set_F1",[](auto& w) { w.shadow_f4.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f2.shadow_f9.shadow_f5.shadow_f2.shadow_f1.shadow_f5.shadow_f1.shadow_f12.reserve_f1(14); w.shadow_f4.shadow_f1.shadow_f1.reserve_f3(1); w.shadow_f4.shadow_f6.reserve_f6(1); w.reserve_f8(29); }, run_fill_M163, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M163>(table); }));
    workloads.push_back(create_workload<RawData_M163, FPGA_Friendly_M163>(suite, "M163_c1", 1, "M163_Set_F1",[](auto& w) { w.shadow_f4.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f2.shadow_f9.shadow_f5.shadow_f2.shadow_f1.shadow_f5.shadow_f1.shadow_f12.reserve_f1(14); w.shadow_f4.shadow_f1.shadow_f1.reserve_f3(1); w.shadow_f4.shadow_f6.reserve_f6(1); w.reserve_f8(29); }, run_fill_M163, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M163>(table); }));
    workloads.push_back(create_workload<RawData_M163, FPGA_Friendly_M163>(suite, "M163_c2", 1, "M163_Set_F1",[](auto& w) { w.shadow_f4.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f2.shadow_f9.shadow_f5.shadow_f2.shadow_f1.shadow_f5.shadow_f1.shadow_f12.reserve_f1(14); w.shadow_f4.shadow_f1.shadow_f1.reserve_f3(1); w.shadow_f4.shadow_f6.reserve_f6(1); w.reserve_f8(29); }, run_fill_M163, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M163>(table); }));
    workloads.push_back(create_workload<RawData_M193, FPGA_Friendly_M193>(suite, "M193_c0", 1, "M193_Set_F1",[](auto& w) { w.shadow_f11.shadow_f2.shadow_f4.shadow_f3.reserve_f2(1); w.shadow_f11.shadow_f2.shadow_f6.shadow_f1.reserve_f3(1); }, run_fill_M193, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M193>(table); }));
    workloads.push_back(create_workload<RawData_M193, FPGA_Friendly_M193>(suite, "M193_c1", 1, "M193_Set_F1",[](auto& w) { w.shadow_f11.shadow_f2.shadow_f4.shadow_f3.reserve_f2(1); w.shadow_f11.shadow_f2.shadow_f6.shadow_f1.reserve_f3(1); }, run_fill_M193, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M193>(table); }));
    workloads.push_back(create_workload<RawData_M193, FPGA_Friendly_M193>(suite, "M193_c2", 1, "M193_Set_F1",[](auto& w) { w.shadow_f11.shadow_f2.shadow_f4.shadow_f3.reserve_f2(1); w.shadow_f11.shadow_f2.shadow_f6.shadow_f1.reserve_f3(1); }, run_fill_M193, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M193>(table); }));
    workloads.push_back(create_workload<RawData_M223, FPGA_Friendly_M223>(suite, "M223_c0", 1, "M223_Set_F1",[](auto& w) { w.shadow_f3.shadow_f1.shadow_f1.reserve_f1(1); w.shadow_f12.shadow_f2.reserve_f3(22); w.shadow_f12.shadow_f2.shadow_f4.reserve_f1(4); w.shadow_f12.shadow_f2.shadow_f4.shadow_f2.shadow_f5.shadow_f1.shadow_f5.shadow_f3.reserve_f3(54); }, run_fill_M223, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M223>(table); }));
    workloads.push_back(create_workload<RawData_M223, FPGA_Friendly_M223>(suite, "M223_c1", 1, "M223_Set_F1",[](auto& w) { w.shadow_f3.shadow_f1.shadow_f1.reserve_f1(1); w.shadow_f12.shadow_f2.reserve_f3(22); w.shadow_f12.shadow_f2.shadow_f4.reserve_f1(4); w.shadow_f12.shadow_f2.shadow_f4.shadow_f2.shadow_f5.shadow_f1.shadow_f5.shadow_f3.reserve_f3(54); }, run_fill_M223, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M223>(table); }));
    workloads.push_back(create_workload<RawData_M223, FPGA_Friendly_M223>(suite, "M223_c2", 1, "M223_Set_F1",[](auto& w) { w.shadow_f3.shadow_f1.shadow_f1.reserve_f1(1); w.shadow_f12.shadow_f2.reserve_f3(22); w.shadow_f12.shadow_f2.shadow_f4.reserve_f1(4); w.shadow_f12.shadow_f2.shadow_f4.shadow_f2.shadow_f5.shadow_f1.shadow_f5.shadow_f3.reserve_f3(54); }, run_fill_M223, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M223>(table); }));
    workloads.push_back(create_workload<RawData_M252, FPGA_Friendly_M252>(suite, "M252_c0", 1, "M252_Set_F1",[](auto& w) { w.shadow_f8.reserve_f6(1); w.shadow_f8.shadow_f7.reserve_f2(64); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.reserve_f1(1); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.shadow_f2.reserve_f1(1); }, run_fill_M252, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M252>(table); }));
    workloads.push_back(create_workload<RawData_M252, FPGA_Friendly_M252>(suite, "M252_c1", 1, "M252_Set_F1",[](auto& w) { w.shadow_f8.reserve_f6(1); w.shadow_f8.shadow_f7.reserve_f2(64); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.reserve_f1(1); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.shadow_f2.reserve_f1(1); }, run_fill_M252, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M252>(table); }));
    workloads.push_back(create_workload<RawData_M252, FPGA_Friendly_M252>(suite, "M252_c2", 1, "M252_Set_F1",[](auto& w) { w.shadow_f8.reserve_f6(1); w.shadow_f8.shadow_f7.reserve_f2(64); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.reserve_f1(1); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.shadow_f2.reserve_f1(1); }, run_fill_M252, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M252>(table); }));
    workloads.push_back(create_workload<RawData_M281, FPGA_Friendly_M281>(suite, "M281_c0", 1, "M281_Set_F1",[](auto& w) { w.shadow_f1.shadow_f6.reserve_f3(1); w.shadow_f6.shadow_f9.reserve_f6(4); w.shadow_f10.shadow_f1.shadow_f3.reserve_f2(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.shadow_f1.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f6.reserve_f1(4); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.reserve_f1(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.shadow_f3.reserve_f3(3); }, run_fill_M281, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M281>(table); }));
    workloads.push_back(create_workload<RawData_M281, FPGA_Friendly_M281>(suite, "M281_c1", 1, "M281_Set_F1",[](auto& w) { w.shadow_f1.shadow_f6.reserve_f3(1); w.shadow_f6.shadow_f9.reserve_f6(4); w.shadow_f10.shadow_f1.shadow_f3.reserve_f2(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.shadow_f1.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f6.reserve_f1(4); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.reserve_f1(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.shadow_f3.reserve_f3(3); }, run_fill_M281, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M281>(table); }));
    workloads.push_back(create_workload<RawData_M281, FPGA_Friendly_M281>(suite, "M281_c2", 1, "M281_Set_F1",[](auto& w) { w.shadow_f1.shadow_f6.reserve_f3(1); w.shadow_f6.shadow_f9.reserve_f6(4); w.shadow_f10.shadow_f1.shadow_f3.reserve_f2(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.shadow_f1.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f6.reserve_f1(4); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.reserve_f1(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.shadow_f3.reserve_f3(3); }, run_fill_M281, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M281>(table); }));
}
#else
void register_bench2(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// Bench3 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench3
void register_bench3(std::vector<Workload>& workloads) {
    std::string suite = "bench3";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c0", 1, "M3_Set_F1",[](auto& w) { w.shadow_f11.reserve_f1(2); }, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c1", 1, "M3_Set_F1",[](auto& w) { w.shadow_f11.reserve_f1(2); }, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3_c2", 1, "M3_Set_F1",[](auto& w) { w.shadow_f11.reserve_f1(2); }, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7_c0", 1, "M7_Set_F1",[](auto& w) {}, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7_c1", 1, "M7_Set_F1",[](auto& w) {}, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7_c2", 1, "M7_Set_F1",[](auto& w) {}, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c0", 1, "M9_Set_F1",[](auto& w) { w.reserve_f3(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c1", 1, "M9_Set_F1",[](auto& w) { w.reserve_f3(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9_c2", 1, "M9_Set_F1",[](auto& w) { w.reserve_f3(1); }, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c0", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c1", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c2", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14_c0", 1, "M14_Set_F1",[](auto& w) { w.shadow_f1.reserve_f1(3); w.reserve_f2(1); }, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14_c1", 1, "M14_Set_F1",[](auto& w) { w.shadow_f1.reserve_f1(3); w.reserve_f2(1); }, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14_c2", 1, "M14_Set_F1",[](auto& w) { w.shadow_f1.reserve_f1(3); w.reserve_f2(1); }, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c0", 1, "M17_Set_F1",[](auto& w) { w.reserve_f2(1); w.reserve_f8(3); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c1", 1, "M17_Set_F1",[](auto& w) { w.reserve_f2(1); w.reserve_f8(3); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c2", 1, "M17_Set_F1",[](auto& w) { w.reserve_f2(1); w.reserve_f8(3); }, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c0", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c1", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19_c2", 1, "M19_Set_F1",[](auto& w) {}, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22_c0", 1, "M22_Set_F1",[](auto& w) {}, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22_c1", 1, "M22_Set_F1",[](auto& w) {}, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22_c2", 1, "M22_Set_F1",[](auto& w) {}, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26_c0", 1, "M26_Set_F1",[](auto& w) { w.reserve_f14(2); }, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26_c1", 1, "M26_Set_F1",[](auto& w) { w.reserve_f14(2); }, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26_c2", 1, "M26_Set_F1",[](auto& w) { w.reserve_f14(2); }, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
}
#else
void register_bench3(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// Bench4 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench4
void register_bench4(std::vector<Workload>& workloads) {
    std::string suite = "bench4";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6_c0", 1, "M6_Set_F1",[](auto& w) {}, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6_c1", 1, "M6_Set_F1",[](auto& w) {}, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6_c2", 1, "M6_Set_F1",[](auto& w) {}, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c0", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c1", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11_c2", 1, "M11_Set_F1",[](auto& w) {}, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c0", 1, "M17_Set_F1",[](auto& w) {}, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c1", 1, "M17_Set_F1",[](auto& w) {}, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17_c2", 1, "M17_Set_F1",[](auto& w) {}, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c0", 1, "M21_Set_F1",[](auto& w) {}, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c1", 1, "M21_Set_F1",[](auto& w) {}, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21_c2", 1, "M21_Set_F1",[](auto& w) {}, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c0", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c1", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25_c2", 1, "M25_Set_F1",[](auto& w) {}, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c0", 1, "M30_Set_F1",[](auto& w) {}, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c1", 1, "M30_Set_F1",[](auto& w) {}, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30_c2", 1, "M30_Set_F1",[](auto& w) {}, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c0", 1, "M35_Set_F1",[](auto& w) {}, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c1", 1, "M35_Set_F1",[](auto& w) {}, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35_c2", 1, "M35_Set_F1",[](auto& w) {}, run_fill_M35, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M35>(table); }));
    workloads.push_back(create_workload<RawData_M39, FPGA_Friendly_M39>(suite, "M39_c0", 1, "M39_Set_F1",[](auto& w) {}, run_fill_M39, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M39>(table); }));
    workloads.push_back(create_workload<RawData_M39, FPGA_Friendly_M39>(suite, "M39_c1", 1, "M39_Set_F1",[](auto& w) {}, run_fill_M39, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M39>(table); }));
    workloads.push_back(create_workload<RawData_M39, FPGA_Friendly_M39>(suite, "M39_c2", 1, "M39_Set_F1",[](auto& w) {}, run_fill_M39, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M39>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c0", 1, "M43_Set_F1",[](auto& w) {}, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c1", 1, "M43_Set_F1",[](auto& w) {}, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c2", 1, "M43_Set_F1",[](auto& w) {}, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
}
#else
void register_bench4(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// Bench5 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench5
void register_bench5(std::vector<Workload>& workloads) {
    std::string suite = "bench5";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c0", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c1", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1_c2", 1, "M1_Set_F1",[](auto& w) {}, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12_c0", 1, "M12_Set_F1",[](auto& w) {}, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12_c1", 1, "M12_Set_F1",[](auto& w) {}, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12_c2", 1, "M12_Set_F1",[](auto& w) {}, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c0", 1, "M23_Set_F1",[](auto& w) { w.shadow_f2.shadow_f4.reserve_f1(10); }, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c1", 1, "M23_Set_F1",[](auto& w) { w.shadow_f2.shadow_f4.reserve_f1(10); }, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23_c2", 1, "M23_Set_F1",[](auto& w) { w.shadow_f2.shadow_f4.reserve_f1(10); }, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M34, FPGA_Friendly_M34>(suite, "M34_c0", 1, "M34_Set_F1",[](auto& w) { w.shadow_f11.shadow_f3.shadow_f1.shadow_f2.shadow_f2.reserve_f8(1); }, run_fill_M34, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M34>(table); }));
    workloads.push_back(create_workload<RawData_M34, FPGA_Friendly_M34>(suite, "M34_c1", 1, "M34_Set_F1",[](auto& w) { w.shadow_f11.shadow_f3.shadow_f1.shadow_f2.shadow_f2.reserve_f8(1); }, run_fill_M34, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M34>(table); }));
    workloads.push_back(create_workload<RawData_M34, FPGA_Friendly_M34>(suite, "M34_c2", 1, "M34_Set_F1",[](auto& w) { w.shadow_f11.shadow_f3.shadow_f1.shadow_f2.shadow_f2.reserve_f8(1); }, run_fill_M34, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M34>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c0", 1, "M43_Set_F1",[](auto& w) { w.shadow_f3.shadow_f3.reserve_f2(4); w.shadow_f12.shadow_f10.shadow_f1.reserve_f11(2); }, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c1", 1, "M43_Set_F1",[](auto& w) { w.shadow_f3.shadow_f3.reserve_f2(4); w.shadow_f12.shadow_f10.shadow_f1.reserve_f11(2); }, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43_c2", 1, "M43_Set_F1",[](auto& w) { w.shadow_f3.shadow_f3.reserve_f2(4); w.shadow_f12.shadow_f10.shadow_f1.reserve_f11(2); }, run_fill_M43, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M43>(table); }));
    workloads.push_back(create_workload<RawData_M54, FPGA_Friendly_M54>(suite, "M54_c0", 1, "M54_Set_F1",[](auto& w) { w.reserve_f1(1); w.reserve_f6(1); w.shadow_f7.reserve_f2(1); }, run_fill_M54, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M54>(table); }));
    workloads.push_back(create_workload<RawData_M54, FPGA_Friendly_M54>(suite, "M54_c1", 1, "M54_Set_F1",[](auto& w) { w.reserve_f1(1); w.reserve_f6(1); w.shadow_f7.reserve_f2(1); }, run_fill_M54, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M54>(table); }));
    workloads.push_back(create_workload<RawData_M54, FPGA_Friendly_M54>(suite, "M54_c2", 1, "M54_Set_F1",[](auto& w) { w.reserve_f1(1); w.reserve_f6(1); w.shadow_f7.reserve_f2(1); }, run_fill_M54, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M54>(table); }));
    workloads.push_back(create_workload<RawData_M64, FPGA_Friendly_M64>(suite, "M64_c0", 1, "M64_Set_F1",[](auto& w) { w.shadow_f7.shadow_f1.shadow_f4.shadow_f2.reserve_f2(226); }, run_fill_M64, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M64>(table); }));
    workloads.push_back(create_workload<RawData_M64, FPGA_Friendly_M64>(suite, "M64_c1", 1, "M64_Set_F1",[](auto& w) { w.shadow_f7.shadow_f1.shadow_f4.shadow_f2.reserve_f2(226); }, run_fill_M64, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M64>(table); }));
    workloads.push_back(create_workload<RawData_M64, FPGA_Friendly_M64>(suite, "M64_c2", 1, "M64_Set_F1",[](auto& w) { w.shadow_f7.shadow_f1.shadow_f4.shadow_f2.reserve_f2(226); }, run_fill_M64, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M64>(table); }));
    workloads.push_back(create_workload<RawData_M72, FPGA_Friendly_M72>(suite, "M72_c0", 1, "M72_Set_F1",[](auto& w) { w.reserve_f1(1); }, run_fill_M72, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M72>(table); }));
    workloads.push_back(create_workload<RawData_M72, FPGA_Friendly_M72>(suite, "M72_c1", 1, "M72_Set_F1",[](auto& w) { w.reserve_f1(1); }, run_fill_M72, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M72>(table); }));
    workloads.push_back(create_workload<RawData_M72, FPGA_Friendly_M72>(suite, "M72_c2", 1, "M72_Set_F1",[](auto& w) { w.reserve_f1(1); }, run_fill_M72, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M72>(table); }));
    workloads.push_back(create_workload<RawData_M82, FPGA_Friendly_M82>(suite, "M82_c0", 1, "M82_Set_F1",[](auto& w) { w.shadow_f8.reserve_f3(10); }, run_fill_M82, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M82>(table); }));
    workloads.push_back(create_workload<RawData_M82, FPGA_Friendly_M82>(suite, "M82_c1", 1, "M82_Set_F1",[](auto& w) { w.shadow_f8.reserve_f3(10); }, run_fill_M82, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M82>(table); }));
    workloads.push_back(create_workload<RawData_M82, FPGA_Friendly_M82>(suite, "M82_c2", 1, "M82_Set_F1",[](auto& w) { w.shadow_f8.reserve_f3(10); }, run_fill_M82, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M82>(table); }));
    workloads.push_back(create_workload<RawData_M92, FPGA_Friendly_M92>(suite, "M92_c0", 1, "M92_Set_F1",[](auto& w) {}, run_fill_M92, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M92>(table); }));
    workloads.push_back(create_workload<RawData_M92, FPGA_Friendly_M92>(suite, "M92_c1", 1, "M92_Set_F1",[](auto& w) {}, run_fill_M92, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M92>(table); }));
    workloads.push_back(create_workload<RawData_M92, FPGA_Friendly_M92>(suite, "M92_c2", 1, "M92_Set_F1",[](auto& w) {}, run_fill_M92, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M92>(table); }));
}
#else
void register_bench5(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// Gnutella Configuration
// ---------------------------------------------------------
#ifdef ENABLE_gnutella
void register_gnutella(std::vector<Workload>& workloads) {
    std::string suite = "gnutella";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;

    auto reserve = [](auto& w) {
    
        w.reserve_fromnodeid(1024);
        w.reserve_tonodeid(1024);

    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));
}
#else
void register_gnutella(std::vector<Workload>& workloads) {}
#endif


// ---------------------------------------------------------
// Lobster Configuration
// ---------------------------------------------------------
#ifdef ENABLE_lobster
void register_lobster(std::vector<Workload>& workloads) {
    std::string suite = "lobster";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;

	 auto reserve = [](auto& w) {
    
        w.reserve_time_ns(1024);
        w.reserve_event_type(1024);
        w.reserve_order_id(1024); 
        w.reserve_size(1024); 
        w.reserve_price(1024); 
        w.reserve_side(1024); 

    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));

}
#else
void register_lobster(std::vector<Workload>& workloads) {}
#endif


// ---------------------------------------------------------
// Tinystories Configuration
// ---------------------------------------------------------
#ifdef ENABLE_tinystories
void register_tinystories(std::vector<Workload>& workloads) {
    std::string suite = "tinystories";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;

    auto reserve = [](auto& w) {
    
        w.reserve_sequence_id();
        w.reserve_token_ids(1024); 
    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));
   
}
#else
void register_tinystories(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// stackoverflow Configuration
// ---------------------------------------------------------
#ifdef ENABLE_stackoverflow
void register_stackoverflow(std::vector<Workload>& workloads) {
    std::string suite = "stackoverflow";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;


    auto reserve = [](auto& w) {
    
        w.reserve_question_id(1024);
        w.reserve_title(1024); 
        w.reserve_body(1024); 
        w.reserve_tags(1024); 
        w.reserve_programming_language(1024); 
        w.reserve_creation_date(1024); 
        w.reserve_score(1024); 
   
    };

	workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));
}
#else
void register_stackoverflow(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// legal Configuration
// ---------------------------------------------------------
#ifdef ENABLE_legal
void register_legal(std::vector<Workload>& workloads) {
    std::string suite = "legal";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;



      auto reserve = [](auto& w) {
        
        
        w.reserve_case_id(1024);
        w.reserve_case_outcome(1024);
        w.reserve_case_title(1024); 
        w.reserve_case_text(1024); 

    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));
}
#else
void register_legal(std::vector<Workload>& workloads) {}
#endif

// ---------------------------------------------------------
// web Configuration
// ---------------------------------------------------------
#ifdef ENABLE_web
void register_web(std::vector<Workload>& workloads) {
    std::string suite = "web";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;

     auto reserve = [](auto& w) {
    
        w.reserve_ip(1024);
        w.reserve_time(1024);
        w.reserve_url(1024); 
        w.reserve_response_status(1024); 

    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, "M1_Set_F1", reserve, run_fill_M1, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, "M2_Set_F1", reserve, run_fill_M2, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M2>(table); }));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, "M3_Set_F1", reserve, run_fill_M3, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M3>(table); }));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, "M4_Set_F1", reserve, run_fill_M4, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M4>(table); }));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, "M5_Set_F1", reserve, run_fill_M5, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M5>(table); }));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, "M6_Set_F1", reserve, run_fill_M6, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M6>(table); }));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, "M7_Set_F1", reserve, run_fill_M7, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M7>(table); }));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, "M8_Set_F1", reserve, run_fill_M8, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M8>(table); }));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, "M9_Set_F1", reserve, run_fill_M9, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M9>(table); }));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, "M10_Set_F1", reserve, run_fill_M10, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M10>(table); }));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, "M11_Set_F1", reserve, run_fill_M11, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M11>(table); }));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, "M12_Set_F1", reserve, run_fill_M12, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M12>(table); }));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, "M13_Set_F1", reserve, run_fill_M13, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M13>(table); }));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, "M14_Set_F1", reserve, run_fill_M14, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M14>(table); }));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, "M15_Set_F1", reserve, run_fill_M15, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M15>(table); }));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, "M16_Set_F1", reserve, run_fill_M16, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M16>(table); }));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, "M17_Set_F1", reserve, run_fill_M17, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M17>(table); }));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, "M18_Set_F1", reserve, run_fill_M18, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M18>(table); }));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, "M19_Set_F1", reserve, run_fill_M19, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M19>(table); }));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, "M20_Set_F1", reserve, run_fill_M20, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M20>(table); }));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, "M21_Set_F1", reserve, run_fill_M21, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M21>(table); }));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, "M22_Set_F1", reserve, run_fill_M22, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M22>(table); }));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, "M23_Set_F1", reserve, run_fill_M23, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M23>(table); }));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, "M24_Set_F1", reserve, run_fill_M24, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M24>(table); }));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, "M25_Set_F1", reserve, run_fill_M25, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M25>(table); }));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, "M26_Set_F1", reserve, run_fill_M26, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M26>(table); }));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, "M27_Set_F1", reserve, run_fill_M27, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M27>(table); }));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, "M28_Set_F1", reserve, run_fill_M28, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M28>(table); }));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, "M29_Set_F1", reserve, run_fill_M29, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M29>(table); }));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, "M30_Set_F1", reserve, run_fill_M30, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M30>(table); }));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, "M31_Set_F1", reserve, run_fill_M31, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M31>(table); }));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, "M32_Set_F1", reserve, run_fill_M32, [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M32>(table); }));
}
#else
void register_web(std::vector<Workload>& workloads) {}
#endif
