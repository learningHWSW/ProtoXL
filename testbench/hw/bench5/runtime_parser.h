
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M89(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M88(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M83(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M91(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M90(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M87(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M86(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M85(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M84(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M82(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M53(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M52(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M47(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M76(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M58(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M51(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M50(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M49(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M48(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M75(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M74(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M73(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M81(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M80(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M79(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M78(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M77(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M72(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M67(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M71(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M70(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M69(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M68(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M65(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M66(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M64(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M63(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M57(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M95(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M93(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M60(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M56(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M55(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M94(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M92(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M61(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M62(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M59(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M54(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
        {"E1_UNSPECIFIED", "0"},
        {"M1::M2::E1_UNSPECIFIED", "0"},
        {"M2::E1_UNSPECIFIED", "0"},
        {"E1_CONST_1", "68"},
        {"M1::M2::E1_CONST_1", "35"},
        {"M2::E1_CONST_1", "35"},
        {"E1_CONST_2", "103"},
        {"M1::M2::E1_CONST_2", "110"},
        {"M2::E1_CONST_2", "110"},
        {"E1_CONST_3", "73"},
        {"M1::M2::E1_CONST_3", "80"},
        {"M2::E1_CONST_3", "80"},
        {"E1_CONST_4", "44"},
        {"M1::M2::E1_CONST_4", "23"},
        {"M2::E1_CONST_4", "23"},
        {"E1_CONST_5", "91"},
        {"M1::M2::E1_CONST_5", "123"},
        {"M2::E1_CONST_5", "123"},
        {"M1::E1_CONST_1", "0"},
        {"M1::E1_CONST_2", "65"},
        {"M1::E1_CONST_3", "67"},
        {"M1::E1_CONST_4", "16"},
        {"M1::E1_CONST_5", "114"},
        {"M12::M17::E1_UNSPECIFIED", "0"},
        {"M17::E1_UNSPECIFIED", "0"},
        {"M12::M17::E1_CONST_1", "96"},
        {"M17::E1_CONST_1", "96"},
        {"M12::M17::E1_CONST_2", "33"},
        {"M17::E1_CONST_2", "33"},
        {"M12::M17::E1_CONST_3", "98"},
        {"M17::E1_CONST_3", "98"},
        {"M12::M17::E1_CONST_4", "16"},
        {"M17::E1_CONST_4", "16"},
        {"M12::M17::E1_CONST_5", "61"},
        {"M17::E1_CONST_5", "61"},
        {"M12::M17::M18::M19::M20::M21::E1_UNSPECIFIED", "0"},
        {"M17::M18::M19::M20::M21::E1_UNSPECIFIED", "0"},
        {"M18::M19::M20::M21::E1_UNSPECIFIED", "0"},
        {"M19::M20::M21::E1_UNSPECIFIED", "0"},
        {"M20::M21::E1_UNSPECIFIED", "0"},
        {"M21::E1_UNSPECIFIED", "0"},
        {"M12::M17::M18::M19::M20::M21::E1_CONST_1", "2"},
        {"M17::M18::M19::M20::M21::E1_CONST_1", "2"},
        {"M18::M19::M20::M21::E1_CONST_1", "2"},
        {"M19::M20::M21::E1_CONST_1", "2"},
        {"M20::M21::E1_CONST_1", "2"},
        {"M21::E1_CONST_1", "2"},
        {"M12::M17::M18::M19::M20::M21::E1_CONST_2", "36"},
        {"M17::M18::M19::M20::M21::E1_CONST_2", "36"},
        {"M18::M19::M20::M21::E1_CONST_2", "36"},
        {"M19::M20::M21::E1_CONST_2", "36"},
        {"M20::M21::E1_CONST_2", "36"},
        {"M21::E1_CONST_2", "36"},
        {"M12::M17::M18::M19::M20::M21::E1_CONST_3", "45"},
        {"M17::M18::M19::M20::M21::E1_CONST_3", "45"},
        {"M18::M19::M20::M21::E1_CONST_3", "45"},
        {"M19::M20::M21::E1_CONST_3", "45"},
        {"M20::M21::E1_CONST_3", "45"},
        {"M21::E1_CONST_3", "45"},
        {"M12::M17::M18::M19::M20::M21::E1_CONST_4", "113"},
        {"M17::M18::M19::M20::M21::E1_CONST_4", "113"},
        {"M18::M19::M20::M21::E1_CONST_4", "113"},
        {"M19::M20::M21::E1_CONST_4", "113"},
        {"M20::M21::E1_CONST_4", "113"},
        {"M21::E1_CONST_4", "113"},
        {"M12::M17::M18::M19::M20::M21::E1_CONST_5", "125"},
        {"M17::M18::M19::M20::M21::E1_CONST_5", "125"},
        {"M18::M19::M20::M21::E1_CONST_5", "125"},
        {"M19::M20::M21::E1_CONST_5", "125"},
        {"M20::M21::E1_CONST_5", "125"},
        {"M21::E1_CONST_5", "125"},
        {"M23::M29::M30::M31::M32::E1_UNSPECIFIED", "0"},
        {"M29::M30::M31::M32::E1_UNSPECIFIED", "0"},
        {"M30::M31::M32::E1_UNSPECIFIED", "0"},
        {"M31::M32::E1_UNSPECIFIED", "0"},
        {"M32::E1_UNSPECIFIED", "0"},
        {"M23::M29::M30::M31::M32::E1_CONST_1", "38"},
        {"M29::M30::M31::M32::E1_CONST_1", "38"},
        {"M30::M31::M32::E1_CONST_1", "38"},
        {"M31::M32::E1_CONST_1", "38"},
        {"M32::E1_CONST_1", "38"},
        {"M23::M29::M30::M31::M32::E1_CONST_2", "7"},
        {"M29::M30::M31::M32::E1_CONST_2", "7"},
        {"M30::M31::M32::E1_CONST_2", "7"},
        {"M31::M32::E1_CONST_2", "7"},
        {"M32::E1_CONST_2", "7"},
        {"M23::M29::M30::M31::M32::E1_CONST_3", "72"},
        {"M29::M30::M31::M32::E1_CONST_3", "72"},
        {"M30::M31::M32::E1_CONST_3", "72"},
        {"M31::M32::E1_CONST_3", "72"},
        {"M32::E1_CONST_3", "72"},
        {"M23::M29::M30::M31::M32::E1_CONST_4", "76"},
        {"M29::M30::M31::M32::E1_CONST_4", "76"},
        {"M30::M31::M32::E1_CONST_4", "76"},
        {"M31::M32::E1_CONST_4", "76"},
        {"M32::E1_CONST_4", "76"},
        {"M23::M29::M30::M31::M32::E1_CONST_5", "47"},
        {"M29::M30::M31::M32::E1_CONST_5", "47"},
        {"M30::M31::M32::E1_CONST_5", "47"},
        {"M31::M32::E1_CONST_5", "47"},
        {"M32::E1_CONST_5", "47"},
        {"M34::E1_UNSPECIFIED", "0"},
        {"M34::E1_CONST_1", "2"},
        {"M34::E1_CONST_2", "50"},
        {"M34::E1_CONST_3", "21"},
        {"M34::E1_CONST_4", "55"},
        {"M34::E1_CONST_5", "56"},
        {"E2_UNSPECIFIED", "0"},
        {"M34::E2_UNSPECIFIED", "0"},
        {"E2_CONST_1", "68"},
        {"M34::E2_CONST_1", "68"},
        {"E2_CONST_2", "43"},
        {"M34::E2_CONST_2", "43"},
        {"E2_CONST_3", "7214"},
        {"M34::E2_CONST_3", "7214"},
        {"E2_CONST_4", "55"},
        {"M34::E2_CONST_4", "55"},
        {"E2_CONST_5", "56"},
        {"M34::E2_CONST_5", "56"},
        {"M34::M37::M38::E1_UNSPECIFIED", "0"},
        {"M37::M38::E1_UNSPECIFIED", "0"},
        {"M38::E1_UNSPECIFIED", "0"},
        {"M34::M37::M38::E1_CONST_1", "99"},
        {"M37::M38::E1_CONST_1", "99"},
        {"M38::E1_CONST_1", "99"},
        {"M34::M37::M38::E1_CONST_2", "40"},
        {"M37::M38::E1_CONST_2", "40"},
        {"M38::E1_CONST_2", "40"},
        {"M34::M37::M38::E1_CONST_3", "104"},
        {"M37::M38::E1_CONST_3", "104"},
        {"M38::E1_CONST_3", "104"},
        {"M34::M37::M38::E1_CONST_4", "19"},
        {"M37::M38::E1_CONST_4", "19"},
        {"M38::E1_CONST_4", "19"},
        {"M34::M37::M38::E1_CONST_5", "115"},
        {"M37::M38::E1_CONST_5", "115"},
        {"M38::E1_CONST_5", "115"},
        {"M43::M44::M46::E1_UNSPECIFIED", "0"},
        {"M44::M46::E1_UNSPECIFIED", "0"},
        {"M46::E1_UNSPECIFIED", "0"},
        {"M43::M44::M46::E1_CONST_1", "64"},
        {"M44::M46::E1_CONST_1", "64"},
        {"M46::E1_CONST_1", "64"},
        {"M43::M44::M46::E1_CONST_2", "66"},
        {"M44::M46::E1_CONST_2", "66"},
        {"M46::E1_CONST_2", "66"},
        {"M43::M44::M46::E1_CONST_3", "102"},
        {"M44::M46::E1_CONST_3", "102"},
        {"M46::E1_CONST_3", "102"},
        {"M43::M44::M46::E1_CONST_4", "24"},
        {"M44::M46::E1_CONST_4", "24"},
        {"M46::E1_CONST_4", "24"},
        {"M43::M44::M46::E1_CONST_5", "28"},
        {"M44::M46::E1_CONST_5", "28"},
        {"M46::E1_CONST_5", "28"},
        {"M43::M48::E1_UNSPECIFIED", "0"},
        {"M48::E1_UNSPECIFIED", "0"},
        {"M43::M48::E1_CONST_1", "5"},
        {"M48::E1_CONST_1", "5"},
        {"M43::M48::E1_CONST_2", "75"},
        {"M48::E1_CONST_2", "75"},
        {"M43::M48::E1_CONST_3", "107"},
        {"M48::E1_CONST_3", "107"},
        {"M43::M48::E1_CONST_4", "77"},
        {"M48::E1_CONST_4", "77"},
        {"M43::M48::E1_CONST_5", "78"},
        {"M48::E1_CONST_5", "78"},
        {"M43::M48::M50::M51::E1_UNSPECIFIED", "0"},
        {"M48::M50::M51::E1_UNSPECIFIED", "0"},
        {"M50::M51::E1_UNSPECIFIED", "0"},
        {"M51::E1_UNSPECIFIED", "0"},
        {"M43::M48::M50::M51::E1_CONST_1", "102"},
        {"M48::M50::M51::E1_CONST_1", "102"},
        {"M50::M51::E1_CONST_1", "102"},
        {"M51::E1_CONST_1", "102"},
        {"M43::M48::M50::M51::E1_CONST_2", "40"},
        {"M48::M50::M51::E1_CONST_2", "40"},
        {"M50::M51::E1_CONST_2", "40"},
        {"M51::E1_CONST_2", "40"},
        {"M43::M48::M50::M51::E1_CONST_3", "82"},
        {"M48::M50::M51::E1_CONST_3", "82"},
        {"M50::M51::E1_CONST_3", "82"},
        {"M51::E1_CONST_3", "82"},
        {"M43::M48::M50::M51::E1_CONST_4", "52"},
        {"M48::M50::M51::E1_CONST_4", "52"},
        {"M50::M51::E1_CONST_4", "52"},
        {"M51::E1_CONST_4", "52"},
        {"M43::M48::M50::M51::E1_CONST_5", "24"},
        {"M48::M50::M51::E1_CONST_5", "24"},
        {"M50::M51::E1_CONST_5", "24"},
        {"M51::E1_CONST_5", "24"},
        {"M54::M55::E1_UNSPECIFIED", "0"},
        {"M55::E1_UNSPECIFIED", "0"},
        {"M54::M55::E1_CONST_1", "1"},
        {"M55::E1_CONST_1", "1"},
        {"M54::M55::E1_CONST_2", "41"},
        {"M55::E1_CONST_2", "41"},
        {"M54::M55::E1_CONST_3", "118"},
        {"M55::E1_CONST_3", "118"},
        {"M54::M55::E1_CONST_4", "61"},
        {"M55::E1_CONST_4", "61"},
        {"M54::M55::E1_CONST_5", "95"},
        {"M55::E1_CONST_5", "95"},
        {"M54::M61::E1_UNSPECIFIED", "0"},
        {"M61::E1_UNSPECIFIED", "0"},
        {"M54::M61::E1_CONST_1", "67"},
        {"M61::E1_CONST_1", "67"},
        {"M54::M61::E1_CONST_2", "38"},
        {"M61::E1_CONST_2", "38"},
        {"M54::M61::E1_CONST_3", "40"},
        {"M61::E1_CONST_3", "40"},
        {"M54::M61::E1_CONST_4", "43"},
        {"M61::E1_CONST_4", "43"},
        {"M54::M61::E1_CONST_5", "78"},
        {"M61::E1_CONST_5", "78"},
        {"M64::E1_UNSPECIFIED", "0"},
        {"M64::E1_CONST_1", "49"},
        {"M64::E1_CONST_2", "18"},
        {"M64::E1_CONST_3", "85"},
        {"M64::E1_CONST_4", "122"},
        {"M64::E1_CONST_5", "94"},
        {"M72::M76::E1_UNSPECIFIED", "0"},
        {"M76::E1_UNSPECIFIED", "0"},
        {"M72::M76::E1_CONST_1", "4"},
        {"M76::E1_CONST_1", "4"},
        {"M72::M76::E1_CONST_2", "104"},
        {"M76::E1_CONST_2", "104"},
        {"M72::M76::E1_CONST_3", "14"},
        {"M76::E1_CONST_3", "14"},
        {"M72::M76::E1_CONST_4", "53"},
        {"M76::E1_CONST_4", "53"},
        {"M72::M76::E1_CONST_5", "91"},
        {"M76::E1_CONST_5", "91"},
        {"M72::M77::E1_UNSPECIFIED", "0"},
        {"M77::E1_UNSPECIFIED", "0"},
        {"M72::M77::E1_CONST_1", "4"},
        {"M77::E1_CONST_1", "4"},
        {"M72::M77::E1_CONST_2", "37"},
        {"M77::E1_CONST_2", "37"},
        {"M72::M77::E1_CONST_3", "40"},
        {"M77::E1_CONST_3", "40"},
        {"M72::M77::E1_CONST_4", "53"},
        {"M77::E1_CONST_4", "53"},
        {"M72::M77::E1_CONST_5", "122"},
        {"M77::E1_CONST_5", "122"},
        {"M82::E1_CONST_1", "0"},
        {"M82::E1_CONST_2", "67"},
        {"M82::E1_CONST_3", "43"},
        {"M82::E1_CONST_4", "78"},
        {"M82::E1_CONST_5", "92"},
        {"M82::M84::M85::M86::M87::E1_UNSPECIFIED", "0"},
        {"M84::M85::M86::M87::E1_UNSPECIFIED", "0"},
        {"M85::M86::M87::E1_UNSPECIFIED", "0"},
        {"M86::M87::E1_UNSPECIFIED", "0"},
        {"M87::E1_UNSPECIFIED", "0"},
        {"M82::M84::M85::M86::M87::E1_CONST_1", "38"},
        {"M84::M85::M86::M87::E1_CONST_1", "38"},
        {"M85::M86::M87::E1_CONST_1", "38"},
        {"M86::M87::E1_CONST_1", "38"},
        {"M87::E1_CONST_1", "38"},
        {"M82::M84::M85::M86::M87::E1_CONST_2", "18"},
        {"M84::M85::M86::M87::E1_CONST_2", "18"},
        {"M85::M86::M87::E1_CONST_2", "18"},
        {"M86::M87::E1_CONST_2", "18"},
        {"M87::E1_CONST_2", "18"},
        {"M82::M84::M85::M86::M87::E1_CONST_3", "20"},
        {"M84::M85::M86::M87::E1_CONST_3", "20"},
        {"M85::M86::M87::E1_CONST_3", "20"},
        {"M86::M87::E1_CONST_3", "20"},
        {"M87::E1_CONST_3", "20"},
        {"M82::M84::M85::M86::M87::E1_CONST_4", "25"},
        {"M84::M85::M86::M87::E1_CONST_4", "25"},
        {"M85::M86::M87::E1_CONST_4", "25"},
        {"M86::M87::E1_CONST_4", "25"},
        {"M87::E1_CONST_4", "25"},
        {"M82::M84::M85::M86::M87::E1_CONST_5", "122"},
        {"M84::M85::M86::M87::E1_CONST_5", "122"},
        {"M85::M86::M87::E1_CONST_5", "122"},
        {"M86::M87::E1_CONST_5", "122"},
        {"M87::E1_CONST_5", "122"},
        {"M82::M84::M85::M86::E1_UNSPECIFIED", "0"},
        {"M84::M85::M86::E1_UNSPECIFIED", "0"},
        {"M85::M86::E1_UNSPECIFIED", "0"},
        {"M86::E1_UNSPECIFIED", "0"},
        {"M82::M84::M85::M86::E1_CONST_1", "68"},
        {"M84::M85::M86::E1_CONST_1", "68"},
        {"M85::M86::E1_CONST_1", "68"},
        {"M86::E1_CONST_1", "68"},
        {"M82::M84::M85::M86::E1_CONST_2", "103"},
        {"M84::M85::M86::E1_CONST_2", "103"},
        {"M85::M86::E1_CONST_2", "103"},
        {"M86::E1_CONST_2", "103"},
        {"M82::M84::M85::M86::E1_CONST_3", "73"},
        {"M84::M85::M86::E1_CONST_3", "73"},
        {"M85::M86::E1_CONST_3", "73"},
        {"M86::E1_CONST_3", "73"},
        {"M82::M84::M85::M86::E1_CONST_4", "44"},
        {"M84::M85::M86::E1_CONST_4", "44"},
        {"M85::M86::E1_CONST_4", "44"},
        {"M86::E1_CONST_4", "44"},
        {"M82::M84::M85::M86::E1_CONST_5", "91"},
        {"M84::M85::M86::E1_CONST_5", "91"},
        {"M85::M86::E1_CONST_5", "91"},
        {"M86::E1_CONST_5", "91"},
    };
    auto it = enum_map.find(val_str);
    if (it != enum_map.end()) return it->second;
    std::string key = val_str;
    while (true) {
        size_t pos = key.find("::");
        if (pos == std::string::npos) break;
        key = key.substr(pos + 2);
        auto it2 = enum_map.find(key);
        if (it2 != enum_map.end()) return it2->second;
    }
    return val_str;  // not an enum constant, return as-is
}

inline void build_table_M89(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M89, f1), FPGA_Friendly_M89::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M89, f2), FPGA_Friendly_M89::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M89, f3), FPGA_Friendly_M89::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M88(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M88, f1), FPGA_Friendly_M88::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M88::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M89(table, base_offset + OFFSET_OF(RawData_M88, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M88::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M83(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M83, f1), FPGA_Friendly_M83::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M83, f2), FPGA_Friendly_M83::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M91(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M91, f1), FPGA_Friendly_M91::header_for_f1, FT_STRING, 1, prefix + "f1"});
}

inline void build_table_M90(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M90::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M91(table, base_offset + OFFSET_OF(RawData_M90, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M90::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M90, f2), FPGA_Friendly_M90::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M90, f3), FPGA_Friendly_M90::header_packed_start_f3, FT_BOOL_PACKED, 0, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M90, f4), FPGA_Friendly_M90::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
}

inline void build_table_M87(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M87, f1), FPGA_Friendly_M87::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M87, f2), FPGA_Friendly_M87::header_for_f2, FT_STRING, 1, prefix + "f2"});
}

inline void build_table_M86(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M86::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M87(table, base_offset + OFFSET_OF(RawData_M86, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M86::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M86, f2), FPGA_Friendly_M86::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M86, f3), FPGA_Friendly_M86::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M86, f4), FPGA_Friendly_M86::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M86, f5), FPGA_Friendly_M86::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M85(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M85::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M86(table, base_offset + OFFSET_OF(RawData_M85, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M85::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M85, f2), FPGA_Friendly_M85::header_for_f2, FT_SINT32, 1, prefix + "f2"});
}

inline void build_table_M84(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M84, f1), FPGA_Friendly_M84::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M84::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M85(table, base_offset + OFFSET_OF(RawData_M84, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M84::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M84, f3), FPGA_Friendly_M84::header_for_f3, FT_STRING, 1, prefix + "f3"});
}

inline void build_table_M82(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f1), FPGA_Friendly_M82::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f2), FPGA_Friendly_M82::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f3), FPGA_Friendly_M82::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M82::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M83(table, base_offset + OFFSET_OF(RawData_M82, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M82::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f5), FPGA_Friendly_M82::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M82::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M84(table, base_offset + OFFSET_OF(RawData_M82, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M82::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M82::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M88(table, base_offset + OFFSET_OF(RawData_M82, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M82::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M82::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M90(table, base_offset + OFFSET_OF(RawData_M82, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M82::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f9), FPGA_Friendly_M82::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f10), FPGA_Friendly_M82::header_for_f10, FT_INT32, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f11), FPGA_Friendly_M82::header_for_f11, FT_INT32, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M82, f12), FPGA_Friendly_M82::header_for_f12, FT_INT32, 1, prefix + "f12"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f1), FPGA_Friendly_M22::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f2), FPGA_Friendly_M22::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f3), FPGA_Friendly_M22::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f1), FPGA_Friendly_M41::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f2), FPGA_Friendly_M41::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f3), FPGA_Friendly_M41::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f4), FPGA_Friendly_M41::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f5), FPGA_Friendly_M41::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f6), FPGA_Friendly_M41::header_for_f6, FT_FLOAT, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f7), FPGA_Friendly_M41::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f8), FPGA_Friendly_M41::header_for_f8, FT_REPEATED_STRING, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f9), FPGA_Friendly_M41::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f10), FPGA_Friendly_M41::header_for_f10, FT_UINT64, 1, prefix + "f10"});
}

inline void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f1), FPGA_Friendly_M40::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M40::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M41(table, base_offset + OFFSET_OF(RawData_M40, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M40::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f1), FPGA_Friendly_M39::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M39::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M40(table, base_offset + OFFSET_OF(RawData_M39, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M39::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f3), FPGA_Friendly_M39::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M38::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M39(table, base_offset + OFFSET_OF(RawData_M38, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M38::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f2), FPGA_Friendly_M38::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f3), FPGA_Friendly_M38::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f4), FPGA_Friendly_M38::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f5), FPGA_Friendly_M38::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f6), FPGA_Friendly_M38::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f7), FPGA_Friendly_M38::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f8), FPGA_Friendly_M38::header_for_f8, FT_INT64, 1, prefix + "f8"});
}

inline void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M37, f1), FPGA_Friendly_M37::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M37, f2), FPGA_Friendly_M37::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M37::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M38(table, base_offset + OFFSET_OF(RawData_M37, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M37::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M53(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M53, f1), FPGA_Friendly_M53::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M53, f2), FPGA_Friendly_M53::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M52(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f1), FPGA_Friendly_M52::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f2), FPGA_Friendly_M52::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f3), FPGA_Friendly_M52::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f4), FPGA_Friendly_M52::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M52::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M53(table, base_offset + OFFSET_OF(RawData_M52, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M52::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
}

inline void build_table_M47(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M47, f1), FPGA_Friendly_M47::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M45, f1), FPGA_Friendly_M45::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f1), FPGA_Friendly_M46::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f2), FPGA_Friendly_M46::header_packed_start_f2, FT_ENUM_PACKED, 0, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f3), FPGA_Friendly_M46::header_for_f3, FT_INT64, 1, prefix + "f3"});
}

inline void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f1), FPGA_Friendly_M44::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M44::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M45(table, base_offset + OFFSET_OF(RawData_M44, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M44::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M44::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M46(table, base_offset + OFFSET_OF(RawData_M44, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M44::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M44::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M47(table, base_offset + OFFSET_OF(RawData_M44, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M44::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
}

inline void build_table_M76(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M76, f1), FPGA_Friendly_M76::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M76, f2), FPGA_Friendly_M76::header_for_f2, FT_UINT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M76, f3), FPGA_Friendly_M76::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M76, f4), FPGA_Friendly_M76::header_for_f4, FT_INT32, 1, prefix + "f4"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f1), FPGA_Friendly_M21::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f2), FPGA_Friendly_M21::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M58(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M58, f1), FPGA_Friendly_M58::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M58, f2), FPGA_Friendly_M58::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M58, f3), FPGA_Friendly_M58::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M51(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f1), FPGA_Friendly_M51::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f2), FPGA_Friendly_M51::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f3), FPGA_Friendly_M51::header_for_f3, FT_DOUBLE, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f4), FPGA_Friendly_M51::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f5), FPGA_Friendly_M51::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M51::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M52(table, base_offset + OFFSET_OF(RawData_M51, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M51::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f7), FPGA_Friendly_M51::header_for_f7, FT_UINT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f8), FPGA_Friendly_M51::header_for_f8, FT_FLOAT, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f9), FPGA_Friendly_M51::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f10), FPGA_Friendly_M51::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f11), FPGA_Friendly_M51::header_for_f11, FT_REPEATED_BYTES, 1, prefix + "f11"});
}

inline void build_table_M50(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M50::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M51(table, base_offset + OFFSET_OF(RawData_M50, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M50::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f2), FPGA_Friendly_M50::header_for_f2, FT_INT64, 1, prefix + "f2"});
}

inline void build_table_M49(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M49, f1), FPGA_Friendly_M49::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M49, f2), FPGA_Friendly_M49::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M48(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M48::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M49(table, base_offset + OFFSET_OF(RawData_M48, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M48::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f2), FPGA_Friendly_M48::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f3), FPGA_Friendly_M48::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f4), FPGA_Friendly_M48::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f5), FPGA_Friendly_M48::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f6), FPGA_Friendly_M48::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f7), FPGA_Friendly_M48::header_for_f7, FT_FIXED64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f8), FPGA_Friendly_M48::header_for_f8, FT_STRING, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f9), FPGA_Friendly_M48::header_for_f9, FT_DOUBLE, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M48::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M50(table, base_offset + OFFSET_OF(RawData_M48, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M48::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
}

inline void build_table_M75(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M75, f1), FPGA_Friendly_M75::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M75, f2), FPGA_Friendly_M75::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
}

inline void build_table_M74(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M74, f1), FPGA_Friendly_M74::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
}

inline void build_table_M73(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M73::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M74(table, base_offset + OFFSET_OF(RawData_M73, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M73::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M73::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M75(table, base_offset + OFFSET_OF(RawData_M73, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M73::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M73, f3), FPGA_Friendly_M73::header_for_f3, FT_BYTES, 1, prefix + "f3"});
}

inline void build_table_M81(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M81, f1), FPGA_Friendly_M81::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M80(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M80::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M81(table, base_offset + OFFSET_OF(RawData_M80, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M80::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M80, f2), FPGA_Friendly_M80::header_for_f2, FT_STRING, 1, prefix + "f2"});
}

inline void build_table_M79(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M79, f1), FPGA_Friendly_M79::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M79::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M80(table, base_offset + OFFSET_OF(RawData_M79, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M79::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M78(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M78::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M79(table, base_offset + OFFSET_OF(RawData_M78, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M78::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M78, f2), FPGA_Friendly_M78::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M77(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M77, f1), FPGA_Friendly_M77::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M77, f2), FPGA_Friendly_M77::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
}

inline void build_table_M72(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f1), FPGA_Friendly_M72::header_packed_start_f1, FT_FIXED64_PACKED, 0, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M72::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M73(table, base_offset + OFFSET_OF(RawData_M72, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M72::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M72::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M76(table, base_offset + OFFSET_OF(RawData_M72, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M72::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M72::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M77(table, base_offset + OFFSET_OF(RawData_M72, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M72::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f5), FPGA_Friendly_M72::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f6), FPGA_Friendly_M72::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f7), FPGA_Friendly_M72::header_for_f7, FT_FLOAT, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f8), FPGA_Friendly_M72::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M72::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M78(table, base_offset + OFFSET_OF(RawData_M72, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M72::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M72, f10), FPGA_Friendly_M72::header_for_f10, FT_INT32, 1, prefix + "f10"});
}

inline void build_table_M67(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M67, f1), FPGA_Friendly_M67::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
}

inline void build_table_M71(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M71, f1), FPGA_Friendly_M71::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M71, f2), FPGA_Friendly_M71::header_packed_start_f2, FT_INT32_PACKED, 0, prefix + "f2"});
}

inline void build_table_M70(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M70, f1), FPGA_Friendly_M70::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M70::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M71(table, base_offset + OFFSET_OF(RawData_M70, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M70::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M69(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M69, f1), FPGA_Friendly_M69::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M69, f2), FPGA_Friendly_M69::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M69, f3), FPGA_Friendly_M69::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M69::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M70(table, base_offset + OFFSET_OF(RawData_M69, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M69::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M69, f5), FPGA_Friendly_M69::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M68(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M68::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M69(table, base_offset + OFFSET_OF(RawData_M68, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M68::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M68, f2), FPGA_Friendly_M68::header_for_f2, FT_STRING, 1, prefix + "f2"});
}

inline void build_table_M65(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M65, f1), FPGA_Friendly_M65::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M66(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M66, f1), FPGA_Friendly_M66::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M64(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M64, f1), FPGA_Friendly_M64::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M64::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M65(table, base_offset + OFFSET_OF(RawData_M64, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M64::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M64::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M66(table, base_offset + OFFSET_OF(RawData_M64, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M64::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M64, f4), FPGA_Friendly_M64::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M64, f5), FPGA_Friendly_M64::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M64::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M67(table, base_offset + OFFSET_OF(RawData_M64, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M64::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M64::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M68(table, base_offset + OFFSET_OF(RawData_M64, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M64::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M64, f8), FPGA_Friendly_M64::header_for_f8, FT_UINT64, 1, prefix + "f8"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f1), FPGA_Friendly_M28::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f1), FPGA_Friendly_M42::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f1), FPGA_Friendly_M5::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M20::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M21(table, base_offset + OFFSET_OF(RawData_M20, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M20::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f2), FPGA_Friendly_M20::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f1), FPGA_Friendly_M19::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M20(table, base_offset + OFFSET_OF(RawData_M19, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M63(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M63, f1), FPGA_Friendly_M63::header_for_f1, FT_UINT32, 1, prefix + "f1"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f1), FPGA_Friendly_M3::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f1), FPGA_Friendly_M11::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f2), FPGA_Friendly_M11::header_for_f2, FT_STRING, 1, prefix + "f2"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M10::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M11(table, base_offset + OFFSET_OF(RawData_M10, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M10::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f2), FPGA_Friendly_M10::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f1), FPGA_Friendly_M9::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M9::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M10(table, base_offset + OFFSET_OF(RawData_M9, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M9::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f1), FPGA_Friendly_M27::header_packed_start_f1, FT_BOOL_PACKED, 0, prefix + "f1"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f1), FPGA_Friendly_M26::header_for_f1, FT_BYTES, 1, prefix + "f1"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f1), FPGA_Friendly_M25::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f1), FPGA_Friendly_M24::header_for_f1, FT_DOUBLE, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M24::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M25(table, base_offset + OFFSET_OF(RawData_M24, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M24::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M24::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M26(table, base_offset + OFFSET_OF(RawData_M24, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M24::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M24::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M27(table, base_offset + OFFSET_OF(RawData_M24, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M24::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f5), FPGA_Friendly_M24::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M57(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M57::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M58(table, base_offset + OFFSET_OF(RawData_M57, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M57::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f2), FPGA_Friendly_M57::header_for_f2, FT_STRING, 1, prefix + "f2"});
}

inline void build_table_M95(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M95, f1), FPGA_Friendly_M95::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f1), FPGA_Friendly_M18::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M18::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M19(table, base_offset + OFFSET_OF(RawData_M18, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M18::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f1), FPGA_Friendly_M17::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f2), FPGA_Friendly_M17::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f3), FPGA_Friendly_M17::header_for_f3, FT_SINT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M17::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M18(table, base_offset + OFFSET_OF(RawData_M17, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M17::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M22(table, base_offset + OFFSET_OF(RawData_M17, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f6), FPGA_Friendly_M17::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f7), FPGA_Friendly_M17::header_for_f7, FT_INT32, 1, prefix + "f7"});
}

inline void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f1), FPGA_Friendly_M35::header_for_f1, FT_UINT64, 1, prefix + "f1"});
}

inline void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f1), FPGA_Friendly_M36::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f2), FPGA_Friendly_M36::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f3), FPGA_Friendly_M36::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f4), FPGA_Friendly_M36::header_for_f4, FT_UINT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f5), FPGA_Friendly_M36::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f1), FPGA_Friendly_M34::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M34::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M35(table, base_offset + OFFSET_OF(RawData_M34, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M34::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f3), FPGA_Friendly_M34::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f4), FPGA_Friendly_M34::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f5), FPGA_Friendly_M34::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f6), FPGA_Friendly_M34::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f7), FPGA_Friendly_M34::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f8), FPGA_Friendly_M34::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f9), FPGA_Friendly_M34::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M34::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M36(table, base_offset + OFFSET_OF(RawData_M34, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M34::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({0, FPGA_Friendly_M34::header_start_f11, FT_SUBMSG_START, 1, prefix + "f11"});
    build_table_M37(table, base_offset + OFFSET_OF(RawData_M34, f11), prefix + "f11.");
    table.push_back({0, FPGA_Friendly_M34::header_end_f11, FT_SUBMSG_END, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f12), FPGA_Friendly_M34::header_for_f12, FT_INT32, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f13), FPGA_Friendly_M34::header_for_f13, FT_UINT64, 1, prefix + "f13"});
    table.push_back({0, FPGA_Friendly_M34::header_start_f14, FT_SUBMSG_START, 1, prefix + "f14"});
    build_table_M42(table, base_offset + OFFSET_OF(RawData_M34, f14), prefix + "f14.");
    table.push_back({0, FPGA_Friendly_M34::header_end_f14, FT_SUBMSG_END, 1, prefix + "f14"});
}

inline void build_table_M93(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M93, f1), FPGA_Friendly_M93::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M60(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M60, f1), FPGA_Friendly_M60::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M60, f2), FPGA_Friendly_M60::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M60, f3), FPGA_Friendly_M60::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M60, f4), FPGA_Friendly_M60::header_for_f4, FT_INT32, 1, prefix + "f4"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f1), FPGA_Friendly_M8::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f2), FPGA_Friendly_M8::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f1), FPGA_Friendly_M7::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M6::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M7(table, base_offset + OFFSET_OF(RawData_M6, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M6::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f2), FPGA_Friendly_M6::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M6::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M8(table, base_offset + OFFSET_OF(RawData_M6, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M6::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M6::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M9(table, base_offset + OFFSET_OF(RawData_M6, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M6::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f1), FPGA_Friendly_M15::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f1), FPGA_Friendly_M14::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M14::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M15(table, base_offset + OFFSET_OF(RawData_M14, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M14::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f3), FPGA_Friendly_M14::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f4), FPGA_Friendly_M14::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f5), FPGA_Friendly_M14::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f6), FPGA_Friendly_M14::header_for_f6, FT_FLOAT, 1, prefix + "f6"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M13::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M14(table, base_offset + OFFSET_OF(RawData_M13, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M13::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f2), FPGA_Friendly_M13::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M56(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M56, f1), FPGA_Friendly_M56::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M56::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M57(table, base_offset + OFFSET_OF(RawData_M56, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M56::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M55(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M55, f1), FPGA_Friendly_M55::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M55, f2), FPGA_Friendly_M55::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M55::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M56(table, base_offset + OFFSET_OF(RawData_M55, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M55::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M94(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M94, f1), FPGA_Friendly_M94::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M94::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M95(table, base_offset + OFFSET_OF(RawData_M94, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M94::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M92(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M92::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M93(table, base_offset + OFFSET_OF(RawData_M92, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M92::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M92::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M94(table, base_offset + OFFSET_OF(RawData_M92, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M92::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M92, f3), FPGA_Friendly_M92::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M92, f4), FPGA_Friendly_M92::header_for_f4, FT_INT32, 1, prefix + "f4"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f1), FPGA_Friendly_M32::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f2), FPGA_Friendly_M32::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f3), FPGA_Friendly_M32::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f4), FPGA_Friendly_M32::header_for_f4, FT_BYTES, 1, prefix + "f4"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f1), FPGA_Friendly_M31::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f2), FPGA_Friendly_M31::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f3), FPGA_Friendly_M31::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f4), FPGA_Friendly_M31::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f5), FPGA_Friendly_M31::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f6), FPGA_Friendly_M31::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M31::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M32(table, base_offset + OFFSET_OF(RawData_M31, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M31::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
}

inline void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f1), FPGA_Friendly_M43::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f2), FPGA_Friendly_M43::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M43::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M44(table, base_offset + OFFSET_OF(RawData_M43, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M43::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f4), FPGA_Friendly_M43::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f5), FPGA_Friendly_M43::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f6), FPGA_Friendly_M43::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f7), FPGA_Friendly_M43::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f8), FPGA_Friendly_M43::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f9), FPGA_Friendly_M43::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f10), FPGA_Friendly_M43::header_for_f10, FT_INT32, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f11), FPGA_Friendly_M43::header_for_f11, FT_UINT64, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M43::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M48(table, base_offset + OFFSET_OF(RawData_M43, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M43::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
}

inline void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f1), FPGA_Friendly_M33::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f2), FPGA_Friendly_M33::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f3), FPGA_Friendly_M33::header_for_f3, FT_BYTES, 1, prefix + "f3"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M30::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M31(table, base_offset + OFFSET_OF(RawData_M30, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f2), FPGA_Friendly_M30::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f1), FPGA_Friendly_M29::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M29::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M30(table, base_offset + OFFSET_OF(RawData_M29, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M29::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f3), FPGA_Friendly_M29::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M29::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M33(table, base_offset + OFFSET_OF(RawData_M29, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M29::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f5), FPGA_Friendly_M29::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f6), FPGA_Friendly_M29::header_for_f6, FT_STRING, 1, prefix + "f6"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M4::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M5(table, base_offset + OFFSET_OF(RawData_M4, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M4::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f2), FPGA_Friendly_M4::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
}

inline void build_table_M61(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M61, f1), FPGA_Friendly_M61::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M61, f2), FPGA_Friendly_M61::header_packed_start_f2, FT_ENUM_PACKED, 0, prefix + "f2"});
}

inline void build_table_M62(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M62, f1), FPGA_Friendly_M62::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M62::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M63(table, base_offset + OFFSET_OF(RawData_M62, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M62::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M2::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M3(table, base_offset + OFFSET_OF(RawData_M2, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M2::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f2), FPGA_Friendly_M2::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f3), FPGA_Friendly_M2::header_for_f3, FT_FLOAT, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f4), FPGA_Friendly_M2::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f5), FPGA_Friendly_M2::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f6), FPGA_Friendly_M2::header_for_f6, FT_FLOAT, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f7), FPGA_Friendly_M2::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M2::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M4(table, base_offset + OFFSET_OF(RawData_M2, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M2::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f9), FPGA_Friendly_M2::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f10), FPGA_Friendly_M2::header_for_f10, FT_BYTES, 1, prefix + "f10"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f1), FPGA_Friendly_M1::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f2), FPGA_Friendly_M1::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M2(table, base_offset + OFFSET_OF(RawData_M1, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f4), FPGA_Friendly_M1::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f5), FPGA_Friendly_M1::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f6), FPGA_Friendly_M1::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f7), FPGA_Friendly_M1::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f8), FPGA_Friendly_M1::header_for_f8, FT_STRING, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f9), FPGA_Friendly_M1::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f10), FPGA_Friendly_M1::header_for_f10, FT_FIXED32, 1, prefix + "f10"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f11, FT_SUBMSG_START, 1, prefix + "f11"});
    build_table_M6(table, base_offset + OFFSET_OF(RawData_M1, f11), prefix + "f11.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f11, FT_SUBMSG_END, 1, prefix + "f11"});
}

inline void build_table_M59(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M59::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M60(table, base_offset + OFFSET_OF(RawData_M59, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M59::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M59, f2), FPGA_Friendly_M59::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M54(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f1), FPGA_Friendly_M54::header_for_f1, FT_REPEATED_STRING, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M54::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M55(table, base_offset + OFFSET_OF(RawData_M54, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M54::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f3), FPGA_Friendly_M54::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M54::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M59(table, base_offset + OFFSET_OF(RawData_M54, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M54::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f5), FPGA_Friendly_M54::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f6), FPGA_Friendly_M54::header_for_f6, FT_REPEATED_STRING, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M54::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M61(table, base_offset + OFFSET_OF(RawData_M54, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M54::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f8), FPGA_Friendly_M54::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M54::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M62(table, base_offset + OFFSET_OF(RawData_M54, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M54::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f1), FPGA_Friendly_M23::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M23::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M24(table, base_offset + OFFSET_OF(RawData_M23, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f3), FPGA_Friendly_M23::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f4), FPGA_Friendly_M23::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f5), FPGA_Friendly_M23::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M23::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M28(table, base_offset + OFFSET_OF(RawData_M23, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M23::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M29(table, base_offset + OFFSET_OF(RawData_M23, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f8), FPGA_Friendly_M23::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f9), FPGA_Friendly_M23::header_for_f9, FT_FLOAT, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f10), FPGA_Friendly_M23::header_for_f10, FT_INT32, 1, prefix + "f10"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f1), FPGA_Friendly_M16::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f2), FPGA_Friendly_M16::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f3), FPGA_Friendly_M16::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M12::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M13(table, base_offset + OFFSET_OF(RawData_M12, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M12::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f2), FPGA_Friendly_M12::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M12::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M16(table, base_offset + OFFSET_OF(RawData_M12, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M12::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f4), FPGA_Friendly_M12::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M12::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M17(table, base_offset + OFFSET_OF(RawData_M12, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M12::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f6), FPGA_Friendly_M12::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f7), FPGA_Friendly_M12::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f8), FPGA_Friendly_M12::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f9), FPGA_Friendly_M12::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f10), FPGA_Friendly_M12::header_for_f10, FT_FIXED64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f11), FPGA_Friendly_M12::header_for_f11, FT_FIXED64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f12), FPGA_Friendly_M12::header_for_f12, FT_BYTES, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f13), FPGA_Friendly_M12::header_for_f13, FT_INT32, 1, prefix + "f13"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M89>(std::vector<FieldEntry>& table) {
    build_table_M89(table, 0, "");
}

template <> inline void build_table_generic<RawData_M88>(std::vector<FieldEntry>& table) {
    build_table_M88(table, 0, "");
}

template <> inline void build_table_generic<RawData_M83>(std::vector<FieldEntry>& table) {
    build_table_M83(table, 0, "");
}

template <> inline void build_table_generic<RawData_M91>(std::vector<FieldEntry>& table) {
    build_table_M91(table, 0, "");
}

template <> inline void build_table_generic<RawData_M90>(std::vector<FieldEntry>& table) {
    build_table_M90(table, 0, "");
}

template <> inline void build_table_generic<RawData_M87>(std::vector<FieldEntry>& table) {
    build_table_M87(table, 0, "");
}

template <> inline void build_table_generic<RawData_M86>(std::vector<FieldEntry>& table) {
    build_table_M86(table, 0, "");
}

template <> inline void build_table_generic<RawData_M85>(std::vector<FieldEntry>& table) {
    build_table_M85(table, 0, "");
}

template <> inline void build_table_generic<RawData_M84>(std::vector<FieldEntry>& table) {
    build_table_M84(table, 0, "");
}

template <> inline void build_table_generic<RawData_M82>(std::vector<FieldEntry>& table) {
    build_table_M82(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M41>(std::vector<FieldEntry>& table) {
    build_table_M41(table, 0, "");
}

template <> inline void build_table_generic<RawData_M40>(std::vector<FieldEntry>& table) {
    build_table_M40(table, 0, "");
}

template <> inline void build_table_generic<RawData_M39>(std::vector<FieldEntry>& table) {
    build_table_M39(table, 0, "");
}

template <> inline void build_table_generic<RawData_M38>(std::vector<FieldEntry>& table) {
    build_table_M38(table, 0, "");
}

template <> inline void build_table_generic<RawData_M37>(std::vector<FieldEntry>& table) {
    build_table_M37(table, 0, "");
}

template <> inline void build_table_generic<RawData_M53>(std::vector<FieldEntry>& table) {
    build_table_M53(table, 0, "");
}

template <> inline void build_table_generic<RawData_M52>(std::vector<FieldEntry>& table) {
    build_table_M52(table, 0, "");
}

template <> inline void build_table_generic<RawData_M47>(std::vector<FieldEntry>& table) {
    build_table_M47(table, 0, "");
}

template <> inline void build_table_generic<RawData_M45>(std::vector<FieldEntry>& table) {
    build_table_M45(table, 0, "");
}

template <> inline void build_table_generic<RawData_M46>(std::vector<FieldEntry>& table) {
    build_table_M46(table, 0, "");
}

template <> inline void build_table_generic<RawData_M44>(std::vector<FieldEntry>& table) {
    build_table_M44(table, 0, "");
}

template <> inline void build_table_generic<RawData_M76>(std::vector<FieldEntry>& table) {
    build_table_M76(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M58>(std::vector<FieldEntry>& table) {
    build_table_M58(table, 0, "");
}

template <> inline void build_table_generic<RawData_M51>(std::vector<FieldEntry>& table) {
    build_table_M51(table, 0, "");
}

template <> inline void build_table_generic<RawData_M50>(std::vector<FieldEntry>& table) {
    build_table_M50(table, 0, "");
}

template <> inline void build_table_generic<RawData_M49>(std::vector<FieldEntry>& table) {
    build_table_M49(table, 0, "");
}

template <> inline void build_table_generic<RawData_M48>(std::vector<FieldEntry>& table) {
    build_table_M48(table, 0, "");
}

template <> inline void build_table_generic<RawData_M75>(std::vector<FieldEntry>& table) {
    build_table_M75(table, 0, "");
}

template <> inline void build_table_generic<RawData_M74>(std::vector<FieldEntry>& table) {
    build_table_M74(table, 0, "");
}

template <> inline void build_table_generic<RawData_M73>(std::vector<FieldEntry>& table) {
    build_table_M73(table, 0, "");
}

template <> inline void build_table_generic<RawData_M81>(std::vector<FieldEntry>& table) {
    build_table_M81(table, 0, "");
}

template <> inline void build_table_generic<RawData_M80>(std::vector<FieldEntry>& table) {
    build_table_M80(table, 0, "");
}

template <> inline void build_table_generic<RawData_M79>(std::vector<FieldEntry>& table) {
    build_table_M79(table, 0, "");
}

template <> inline void build_table_generic<RawData_M78>(std::vector<FieldEntry>& table) {
    build_table_M78(table, 0, "");
}

template <> inline void build_table_generic<RawData_M77>(std::vector<FieldEntry>& table) {
    build_table_M77(table, 0, "");
}

template <> inline void build_table_generic<RawData_M72>(std::vector<FieldEntry>& table) {
    build_table_M72(table, 0, "");
}

template <> inline void build_table_generic<RawData_M67>(std::vector<FieldEntry>& table) {
    build_table_M67(table, 0, "");
}

template <> inline void build_table_generic<RawData_M71>(std::vector<FieldEntry>& table) {
    build_table_M71(table, 0, "");
}

template <> inline void build_table_generic<RawData_M70>(std::vector<FieldEntry>& table) {
    build_table_M70(table, 0, "");
}

template <> inline void build_table_generic<RawData_M69>(std::vector<FieldEntry>& table) {
    build_table_M69(table, 0, "");
}

template <> inline void build_table_generic<RawData_M68>(std::vector<FieldEntry>& table) {
    build_table_M68(table, 0, "");
}

template <> inline void build_table_generic<RawData_M65>(std::vector<FieldEntry>& table) {
    build_table_M65(table, 0, "");
}

template <> inline void build_table_generic<RawData_M66>(std::vector<FieldEntry>& table) {
    build_table_M66(table, 0, "");
}

template <> inline void build_table_generic<RawData_M64>(std::vector<FieldEntry>& table) {
    build_table_M64(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M42>(std::vector<FieldEntry>& table) {
    build_table_M42(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M63>(std::vector<FieldEntry>& table) {
    build_table_M63(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M57>(std::vector<FieldEntry>& table) {
    build_table_M57(table, 0, "");
}

template <> inline void build_table_generic<RawData_M95>(std::vector<FieldEntry>& table) {
    build_table_M95(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M35>(std::vector<FieldEntry>& table) {
    build_table_M35(table, 0, "");
}

template <> inline void build_table_generic<RawData_M36>(std::vector<FieldEntry>& table) {
    build_table_M36(table, 0, "");
}

template <> inline void build_table_generic<RawData_M34>(std::vector<FieldEntry>& table) {
    build_table_M34(table, 0, "");
}

template <> inline void build_table_generic<RawData_M93>(std::vector<FieldEntry>& table) {
    build_table_M93(table, 0, "");
}

template <> inline void build_table_generic<RawData_M60>(std::vector<FieldEntry>& table) {
    build_table_M60(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M56>(std::vector<FieldEntry>& table) {
    build_table_M56(table, 0, "");
}

template <> inline void build_table_generic<RawData_M55>(std::vector<FieldEntry>& table) {
    build_table_M55(table, 0, "");
}

template <> inline void build_table_generic<RawData_M94>(std::vector<FieldEntry>& table) {
    build_table_M94(table, 0, "");
}

template <> inline void build_table_generic<RawData_M92>(std::vector<FieldEntry>& table) {
    build_table_M92(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M43>(std::vector<FieldEntry>& table) {
    build_table_M43(table, 0, "");
}

template <> inline void build_table_generic<RawData_M33>(std::vector<FieldEntry>& table) {
    build_table_M33(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M61>(std::vector<FieldEntry>& table) {
    build_table_M61(table, 0, "");
}

template <> inline void build_table_generic<RawData_M62>(std::vector<FieldEntry>& table) {
    build_table_M62(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M59>(std::vector<FieldEntry>& table) {
    build_table_M59(table, 0, "");
}

template <> inline void build_table_generic<RawData_M54>(std::vector<FieldEntry>& table) {
    build_table_M54(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

