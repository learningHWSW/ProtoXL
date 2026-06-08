#include "benchmark_registry.h"
#include "serialize.h"      
#include "benchmark_data.h" 
#include "fpga_wrappers.h"  
#include "scenario_loader.h"

// ---------------------------------------------------------
// Bench0 Configuration
// ---------------------------------------------------------
#ifdef ENABLE_bench0
void register_bench0(std::vector<Workload>& workloads) {
    std::string suite = "bench0";
    std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) { w.shadow_f17.shadow_f2.reserve_f3(1); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1,[](auto& w) {}, run_fill_M10));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1,[](auto& w) { w.shadow_f9.reserve_f3(1); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1,[](auto& w) { w.shadow_f5.reserve_f8(3); w.reserve_f13(1); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1,[](auto& w) {}, run_fill_M25));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1,[](auto& w) { w.reserve_f7(1); w.shadow_f14.reserve_f4(1); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M36, FPGA_Friendly_M36>(suite, "M36", 1, Load_M36_Set_F1,[](auto& w) {}, run_fill_M36));
    workloads.push_back(create_workload<RawData_M42, FPGA_Friendly_M42>(suite, "M42", 1, Load_M42_Set_F1,[](auto& w) { w.shadow_f7.reserve_f4(1); }, run_fill_M42));
    workloads.push_back(create_workload<RawData_M48, FPGA_Friendly_M48>(suite, "M48", 1, Load_M48_Set_F1,[](auto& w) { w.shadow_f6.reserve_f5(1); }, run_fill_M48));
    workloads.push_back(create_workload<RawData_M52, FPGA_Friendly_M52>(suite, "M52", 1, Load_M52_Set_F1,[](auto& w) {}, run_fill_M52));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) {}, run_fill_M1));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1,[](auto& w) {}, run_fill_M3));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1,[](auto& w) {}, run_fill_M5));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1,[](auto& w) { w.reserve_f1(1); w.shadow_f5.reserve_f1(9); w.shadow_f5.reserve_f2(1); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1,[](auto& w) {}, run_fill_M13));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1,[](auto& w) {}, run_fill_M15));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1,[](auto& w) { w.reserve_f4(5); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1,[](auto& w) {}, run_fill_M19));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1,[](auto& w) {}, run_fill_M23));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1,[](auto& w) {}, run_fill_M25));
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
     workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) { w.shadow_f2.reserve_f2(4); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.shadow_f3.shadow_f1.shadow_f2.shadow_f4.reserve_f9(3); w.shadow_f8.shadow_f1.shadow_f1.shadow_f3.shadow_f2.shadow_f3.reserve_f4(5); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35", 1, Load_M35_Set_F1,[](auto& w) { w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f1.reserve_f7(5); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.reserve_f7(4); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f5(1); w.shadow_f2.shadow_f7.shadow_f2.shadow_f2.shadow_f3.shadow_f3.shadow_f2.shadow_f10.shadow_f2.shadow_f2.shadow_f2.shadow_f3.shadow_f11.reserve_f6(2); w.shadow_f13.shadow_f1.reserve_f1(10); }, run_fill_M35));
    workloads.push_back(create_workload<RawData_M68, FPGA_Friendly_M68>(suite, "M68", 1, Load_M68_Set_F1,[](auto& w) { w.shadow_f6.reserve_f5(2); w.shadow_f11.shadow_f2.shadow_f2.reserve_f4(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f1.shadow_f1.shadow_f2.reserve_f7(1); w.shadow_f11.shadow_f3.shadow_f3.shadow_f6.shadow_f2.reserve_f4(1); w.shadow_f12.shadow_f2.shadow_f2.reserve_f1(3); w.reserve_f14(4); }, run_fill_M68));
    workloads.push_back(create_workload<RawData_M104, FPGA_Friendly_M104>(suite, "M104", 1, Load_M104_Set_F1,[](auto& w) { w.shadow_f2.reserve_f3(1); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f1(3); w.shadow_f2.shadow_f5.shadow_f2.shadow_f4.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f6.reserve_f2(4); w.reserve_f6(62); }, run_fill_M104));
    workloads.push_back(create_workload<RawData_M129, FPGA_Friendly_M129>(suite, "M129", 1, Load_M129_Set_F1,[](auto& w) { w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.shadow_f2.shadow_f2.shadow_f2.reserve_f5(2); w.shadow_f7.shadow_f4.shadow_f2.shadow_f1.shadow_f4.shadow_f2.reserve_f3(128); }, run_fill_M129));
    workloads.push_back(create_workload<RawData_M163, FPGA_Friendly_M163>(suite, "M163", 1, Load_M163_Set_F1,[](auto& w) { w.shadow_f4.shadow_f1.shadow_f1.shadow_f2.shadow_f2.shadow_f2.shadow_f9.shadow_f5.shadow_f2.shadow_f1.shadow_f5.shadow_f1.shadow_f12.reserve_f1(14); w.shadow_f4.shadow_f1.shadow_f1.reserve_f3(1); w.shadow_f4.shadow_f6.reserve_f6(1); w.reserve_f8(29); }, run_fill_M163));
    workloads.push_back(create_workload<RawData_M193, FPGA_Friendly_M193>(suite, "M193", 1, Load_M193_Set_F1,[](auto& w) { w.shadow_f11.shadow_f2.shadow_f4.shadow_f3.reserve_f2(1); w.shadow_f11.shadow_f2.shadow_f6.shadow_f1.reserve_f3(1); }, run_fill_M193));
    workloads.push_back(create_workload<RawData_M223, FPGA_Friendly_M223>(suite, "M223", 1, Load_M223_Set_F1,[](auto& w) { w.shadow_f3.shadow_f1.shadow_f1.reserve_f1(1); w.shadow_f12.shadow_f2.reserve_f3(22); w.shadow_f12.shadow_f2.shadow_f4.reserve_f1(4); w.shadow_f12.shadow_f2.shadow_f4.shadow_f2.shadow_f5.shadow_f1.shadow_f5.shadow_f3.reserve_f3(54); }, run_fill_M223));
    workloads.push_back(create_workload<RawData_M252, FPGA_Friendly_M252>(suite, "M252", 1, Load_M252_Set_F1,[](auto& w) { w.shadow_f8.reserve_f6(1); w.shadow_f8.shadow_f7.reserve_f2(64); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.reserve_f1(1); w.shadow_f10.shadow_f2.shadow_f2.shadow_f9.shadow_f8.shadow_f1.shadow_f2.shadow_f5.shadow_f2.shadow_f3.shadow_f6.shadow_f2.reserve_f1(1); }, run_fill_M252));
    workloads.push_back(create_workload<RawData_M281, FPGA_Friendly_M281>(suite, "M281", 1, Load_M281_Set_F1,[](auto& w) { w.shadow_f1.shadow_f6.reserve_f3(1); w.shadow_f6.shadow_f9.reserve_f6(4); w.shadow_f10.shadow_f1.shadow_f3.reserve_f2(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.shadow_f1.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f4.reserve_f2(1); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f6.reserve_f1(4); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.reserve_f1(3); w.shadow_f10.shadow_f1.shadow_f3.shadow_f4.shadow_f9.shadow_f3.reserve_f3(3); }, run_fill_M281));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) {}, run_fill_M1));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1,[](auto& w) { w.shadow_f11.reserve_f1(2); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1,[](auto& w) {}, run_fill_M7));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1,[](auto& w) { w.reserve_f3(1); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1,[](auto& w) {}, run_fill_M11));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1,[](auto& w) { w.shadow_f1.reserve_f1(3); w.reserve_f2(1); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1,[](auto& w) { w.reserve_f2(1); w.reserve_f8(3); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1,[](auto& w) {}, run_fill_M19));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1,[](auto& w) {}, run_fill_M22));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1,[](auto& w) { w.reserve_f14(2); }, run_fill_M26));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) {}, run_fill_M1));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1,[](auto& w) {}, run_fill_M6));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1,[](auto& w) {}, run_fill_M11));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1,[](auto& w) {}, run_fill_M17));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1,[](auto& w) {}, run_fill_M21));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1,[](auto& w) {}, run_fill_M25));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1,[](auto& w) {}, run_fill_M30));
    workloads.push_back(create_workload<RawData_M35, FPGA_Friendly_M35>(suite, "M35", 1, Load_M35_Set_F1,[](auto& w) {}, run_fill_M35));
    workloads.push_back(create_workload<RawData_M39, FPGA_Friendly_M39>(suite, "M39", 1, Load_M39_Set_F1,[](auto& w) {}, run_fill_M39));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43", 1, Load_M43_Set_F1,[](auto& w) {}, run_fill_M43));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1,[](auto& w) {}, run_fill_M1));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1,[](auto& w) {}, run_fill_M12));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1,[](auto& w) { w.shadow_f2.shadow_f4.reserve_f1(10); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M34, FPGA_Friendly_M34>(suite, "M34", 1, Load_M34_Set_F1,[](auto& w) { w.shadow_f11.shadow_f3.shadow_f1.shadow_f2.shadow_f2.reserve_f8(1); }, run_fill_M34));
    workloads.push_back(create_workload<RawData_M43, FPGA_Friendly_M43>(suite, "M43", 1, Load_M43_Set_F1,[](auto& w) { w.shadow_f3.shadow_f3.reserve_f2(4); w.shadow_f12.shadow_f10.shadow_f1.reserve_f11(2); }, run_fill_M43));
    workloads.push_back(create_workload<RawData_M54, FPGA_Friendly_M54>(suite, "M54", 1, Load_M54_Set_F1,[](auto& w) { w.reserve_f1(1); w.reserve_f6(1); w.shadow_f7.reserve_f2(1); }, run_fill_M54));
    workloads.push_back(create_workload<RawData_M64, FPGA_Friendly_M64>(suite, "M64", 1, Load_M64_Set_F1,[](auto& w) { w.shadow_f7.shadow_f1.shadow_f4.shadow_f2.reserve_f2(226); }, run_fill_M64));
    workloads.push_back(create_workload<RawData_M72, FPGA_Friendly_M72>(suite, "M72", 1, Load_M72_Set_F1,[](auto& w) { w.reserve_f1(1); }, run_fill_M72));
    workloads.push_back(create_workload<RawData_M82, FPGA_Friendly_M82>(suite, "M82", 1, Load_M82_Set_F1,[](auto& w) { w.shadow_f8.reserve_f3(10); }, run_fill_M82));
    workloads.push_back(create_workload<RawData_M92, FPGA_Friendly_M92>(suite, "M92", 1, Load_M92_Set_F1,[](auto& w) {}, run_fill_M92));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, [](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1,[](auto& w){ w.reserve_fromnodeid(650); w.reserve_tonodeid(650); }, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1,[](auto& w){ w.reserve_fromnodeid(627); w.reserve_tonodeid(627); }, run_fill_M32));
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
	workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1, [](auto& w){ w.reserve_rows(4603); }, run_fill_M32));
    //workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(
    //    suite, "M32", 1, Load_M32_Set_F1, 
    //    [](auto& w) { 
    //        w.reserve_rows(4603); 
    //        for (size_t i = 0; i < 4603; ++i) {
    //            w.shadow_rows[i].reserve_nested_items(5); 
    //        }
    //    }, 
    //    run_fill_M32
    //));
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

	auto reserve_m1_to_m9 = [](auto& w) {
        w.reserve_sequences(20);
        for(size_t i = 0; i < 20; ++i) {
            w.shadow_sequences[i].reserve_token_ids(1024);
        }
    };
    auto reserve_m10_to_m32 = [](auto& w) {
        w.reserve_sequences(20);
        for(size_t i = 0; i < 20; ++i) {
            w.shadow_sequences[i].reserve_token_ids(1024);
        }
    };

    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, reserve_m1_to_m9, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, reserve_m1_to_m9, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, reserve_m1_to_m9, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, reserve_m1_to_m9, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, reserve_m1_to_m9, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, reserve_m1_to_m9, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, reserve_m1_to_m9, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, reserve_m1_to_m9, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, reserve_m1_to_m9, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1, reserve_m10_to_m32, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1, reserve_m10_to_m32, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1, reserve_m10_to_m32, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1, reserve_m10_to_m32, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1, reserve_m10_to_m32, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1, reserve_m10_to_m32, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1, reserve_m10_to_m32, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1, reserve_m10_to_m32, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1, reserve_m10_to_m32, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1, reserve_m10_to_m32, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1, reserve_m10_to_m32, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1, reserve_m10_to_m32, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1, reserve_m10_to_m32, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1, reserve_m10_to_m32, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1, reserve_m10_to_m32, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1, reserve_m10_to_m32, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1, reserve_m10_to_m32, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1, reserve_m10_to_m32, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1, reserve_m10_to_m32, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1, reserve_m10_to_m32, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1, reserve_m10_to_m32, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1, reserve_m10_to_m32, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1, reserve_m10_to_m32, run_fill_M32));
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
	  workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1, [](auto& w){ w.reserve_rows(4603); }, run_fill_M32));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1, [](auto& w){ w.reserve_rows(4603); }, run_fill_M32));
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
    workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(suite, "M1", 1, Load_M1_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M1));
    workloads.push_back(create_workload<RawData_M2, FPGA_Friendly_M2>(suite, "M2", 1, Load_M2_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M2));
    workloads.push_back(create_workload<RawData_M3, FPGA_Friendly_M3>(suite, "M3", 1, Load_M3_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M3));
    workloads.push_back(create_workload<RawData_M4, FPGA_Friendly_M4>(suite, "M4", 1, Load_M4_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M4));
    workloads.push_back(create_workload<RawData_M5, FPGA_Friendly_M5>(suite, "M5", 1, Load_M5_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M5));
    workloads.push_back(create_workload<RawData_M6, FPGA_Friendly_M6>(suite, "M6", 1, Load_M6_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M6));
    workloads.push_back(create_workload<RawData_M7, FPGA_Friendly_M7>(suite, "M7", 1, Load_M7_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M7));
    workloads.push_back(create_workload<RawData_M8, FPGA_Friendly_M8>(suite, "M8", 1, Load_M8_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M8));
    workloads.push_back(create_workload<RawData_M9, FPGA_Friendly_M9>(suite, "M9", 1, Load_M9_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M9));
    workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>(suite, "M10", 1, Load_M10_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M10));
    workloads.push_back(create_workload<RawData_M11, FPGA_Friendly_M11>(suite, "M11", 1, Load_M11_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M11));
    workloads.push_back(create_workload<RawData_M12, FPGA_Friendly_M12>(suite, "M12", 1, Load_M12_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M12));
    workloads.push_back(create_workload<RawData_M13, FPGA_Friendly_M13>(suite, "M13", 1, Load_M13_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M13));
    workloads.push_back(create_workload<RawData_M14, FPGA_Friendly_M14>(suite, "M14", 1, Load_M14_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M14));
    workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>(suite, "M15", 1, Load_M15_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M15));
    workloads.push_back(create_workload<RawData_M16, FPGA_Friendly_M16>(suite, "M16", 1, Load_M16_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M16));
    workloads.push_back(create_workload<RawData_M17, FPGA_Friendly_M17>(suite, "M17", 1, Load_M17_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M17));
    workloads.push_back(create_workload<RawData_M18, FPGA_Friendly_M18>(suite, "M18", 1, Load_M18_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M18));
    workloads.push_back(create_workload<RawData_M19, FPGA_Friendly_M19>(suite, "M19", 1, Load_M19_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M19));
    workloads.push_back(create_workload<RawData_M20, FPGA_Friendly_M20>(suite, "M20", 1, Load_M20_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M20));
    workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>(suite, "M21", 1, Load_M21_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M21));
    workloads.push_back(create_workload<RawData_M22, FPGA_Friendly_M22>(suite, "M22", 1, Load_M22_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M22));
    workloads.push_back(create_workload<RawData_M23, FPGA_Friendly_M23>(suite, "M23", 1, Load_M23_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M23));
    workloads.push_back(create_workload<RawData_M24, FPGA_Friendly_M24>(suite, "M24", 1, Load_M24_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M24));
    workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>(suite, "M25", 1, Load_M25_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M25));
    workloads.push_back(create_workload<RawData_M26, FPGA_Friendly_M26>(suite, "M26", 1, Load_M26_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M26));
    workloads.push_back(create_workload<RawData_M27, FPGA_Friendly_M27>(suite, "M27", 1, Load_M27_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M27));
    workloads.push_back(create_workload<RawData_M28, FPGA_Friendly_M28>(suite, "M28", 1, Load_M28_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M28));
    workloads.push_back(create_workload<RawData_M29, FPGA_Friendly_M29>(suite, "M29", 1, Load_M29_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M29));
    workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>(suite, "M30", 1, Load_M30_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M30));
    workloads.push_back(create_workload<RawData_M31, FPGA_Friendly_M31>(suite, "M31", 1, Load_M31_Set_F1, [](auto& w){ w.reserve_rows(4623); }, run_fill_M31));
    workloads.push_back(create_workload<RawData_M32, FPGA_Friendly_M32>(suite, "M32", 1, Load_M32_Set_F1, [](auto& w){ w.reserve_rows(4603); }, run_fill_M32));
}
#else
void register_web(std::vector<Workload>& workloads) {}
#endif
