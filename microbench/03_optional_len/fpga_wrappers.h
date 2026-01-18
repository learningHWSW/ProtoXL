
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

struct DynBuf {
    uint8_t* data;
    size_t capacity;
    size_t offset; 
    size_t growth_factor;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), growth_factor(gf) {
        data = (uint8_t*)std::malloc(capacity);
        if (!data) exit(1);
    }
    ~DynBuf() { if(data) std::free(data); }

    void reserve(size_t required_size) {
        if (capacity < required_size) {
            grow(required_size);
        }
    }

    void grow(size_t required_size) {
        size_t new_cap = capacity ? capacity : 1024;
        while (new_cap < required_size) {
            new_cap *= growth_factor;
            if (new_cap < capacity) { new_cap = required_size; break; } 
        }
        uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
        if (!new_data) exit(1);
        data = new_data;
        capacity = new_cap;
    }

    FORCE_INLINE uint8_t* alloc(size_t size) {
        if (UNLIKELY(offset + size > capacity)) grow(offset + size);
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }
};

class FPGA_Friendly_M1 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 40100000;
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    static constexpr uint64_t header_for_f2 = 33554945ULL;
    static constexpr uint64_t header_for_f3 = 50332161ULL;
    static constexpr uint64_t header_for_f4 = 67109377ULL;
    static constexpr uint64_t header_for_f5 = 83886593ULL;
    static constexpr uint64_t header_for_f6 = 100663809ULL;
    static constexpr uint64_t header_for_f7 = 117441025ULL;
    static constexpr uint64_t header_for_f8 = 134218241ULL;
    static constexpr uint64_t header_for_f9 = 150995457ULL;
    static constexpr uint64_t header_for_f10 = 167772673ULL;
    static constexpr uint64_t header_for_f11 = 184549889ULL;
    static constexpr uint64_t header_for_f12 = 201327105ULL;
    static constexpr uint64_t header_for_f13 = 218104321ULL;
    static constexpr uint64_t header_for_f14 = 234881537ULL;
    static constexpr uint64_t header_for_f15 = 251658753ULL;
    static constexpr uint64_t header_for_f16 = 268435969ULL;
    static constexpr uint64_t header_for_f17 = 285213185ULL;
    static constexpr uint64_t header_for_f18 = 301990401ULL;
    static constexpr uint64_t header_for_f19 = 318767617ULL;
    static constexpr uint64_t header_for_f20 = 335544833ULL;
    static constexpr uint64_t header_for_f21 = 352322049ULL;
    static constexpr uint64_t header_for_f22 = 369099265ULL;
    static constexpr uint64_t header_for_f23 = 385876481ULL;
    static constexpr uint64_t header_for_f24 = 402653697ULL;
    static constexpr uint64_t header_for_f25 = 419430913ULL;
    static constexpr uint64_t header_for_f26 = 436208129ULL;
    static constexpr uint64_t header_for_f27 = 452985345ULL;
    static constexpr uint64_t header_for_f28 = 469762561ULL;
    static constexpr uint64_t header_for_f29 = 486539777ULL;
    static constexpr uint64_t header_for_f30 = 503316993ULL;
    static constexpr uint64_t header_for_f31 = 520094209ULL;
    static constexpr uint64_t header_for_f32 = 536871425ULL;
    static constexpr uint64_t header_for_f33 = 553648641ULL;
    static constexpr uint64_t header_for_f34 = 570425857ULL;
    static constexpr uint64_t header_for_f35 = 587203073ULL;
    static constexpr uint64_t header_for_f36 = 603980289ULL;
    static constexpr uint64_t header_for_f37 = 620757505ULL;
    static constexpr uint64_t header_for_f38 = 637534721ULL;
    static constexpr uint64_t header_for_f39 = 654311937ULL;
    static constexpr uint64_t header_for_f40 = 671089153ULL;
    static constexpr uint64_t header_for_f41 = 687866369ULL;
    static constexpr uint64_t header_for_f42 = 704643585ULL;
    static constexpr uint64_t header_for_f43 = 721420801ULL;
    static constexpr uint64_t header_for_f44 = 738198017ULL;
    static constexpr uint64_t header_for_f45 = 754975233ULL;
    static constexpr uint64_t header_for_f46 = 771752449ULL;
    static constexpr uint64_t header_for_f47 = 788529665ULL;
    static constexpr uint64_t header_for_f48 = 805306881ULL;
    static constexpr uint64_t header_for_f49 = 822084097ULL;
    static constexpr uint64_t header_for_f50 = 838861313ULL;
    static constexpr uint64_t header_for_f51 = 855638529ULL;
    static constexpr uint64_t header_for_f52 = 872415745ULL;
    static constexpr uint64_t header_for_f53 = 889192961ULL;
    static constexpr uint64_t header_for_f54 = 905970177ULL;
    static constexpr uint64_t header_for_f55 = 922747393ULL;
    static constexpr uint64_t header_for_f56 = 939524609ULL;
    static constexpr uint64_t header_for_f57 = 956301825ULL;
    static constexpr uint64_t header_for_f58 = 973079041ULL;
    static constexpr uint64_t header_for_f59 = 989856257ULL;
    static constexpr uint64_t header_for_f60 = 1006633473ULL;
    static constexpr uint64_t header_for_f61 = 1023410689ULL;
    static constexpr uint64_t header_for_f62 = 1040187905ULL;
    static constexpr uint64_t header_for_f63 = 1056965121ULL;
    static constexpr uint64_t header_for_f64 = 1073742337ULL;
    static constexpr uint64_t header_for_f65 = 1090519553ULL;
    static constexpr uint64_t header_for_f66 = 1107296769ULL;
    static constexpr uint64_t header_for_f67 = 1124073985ULL;
    static constexpr uint64_t header_for_f68 = 1140851201ULL;
    static constexpr uint64_t header_for_f69 = 1157628417ULL;
    static constexpr uint64_t header_for_f70 = 1174405633ULL;
    static constexpr uint64_t header_for_f71 = 1191182849ULL;
    static constexpr uint64_t header_for_f72 = 1207960065ULL;
    static constexpr uint64_t header_for_f73 = 1224737281ULL;
    static constexpr uint64_t header_for_f74 = 1241514497ULL;
    static constexpr uint64_t header_for_f75 = 1258291713ULL;
    static constexpr uint64_t header_for_f76 = 1275068929ULL;
    static constexpr uint64_t header_for_f77 = 1291846145ULL;
    static constexpr uint64_t header_for_f78 = 1308623361ULL;
    static constexpr uint64_t header_for_f79 = 1325400577ULL;
    static constexpr uint64_t header_for_f80 = 1342177793ULL;
    static constexpr uint64_t header_for_f81 = 1358955009ULL;
    static constexpr uint64_t header_for_f82 = 1375732225ULL;
    static constexpr uint64_t header_for_f83 = 1392509441ULL;
    static constexpr uint64_t header_for_f84 = 1409286657ULL;
    static constexpr uint64_t header_for_f85 = 1426063873ULL;
    static constexpr uint64_t header_for_f86 = 1442841089ULL;
    static constexpr uint64_t header_for_f87 = 1459618305ULL;
    static constexpr uint64_t header_for_f88 = 1476395521ULL;
    static constexpr uint64_t header_for_f89 = 1493172737ULL;
    static constexpr uint64_t header_for_f90 = 1509949953ULL;
    static constexpr uint64_t header_for_f91 = 1526727169ULL;
    static constexpr uint64_t header_for_f92 = 1543504385ULL;
    static constexpr uint64_t header_for_f93 = 1560281601ULL;
    static constexpr uint64_t header_for_f94 = 1577058817ULL;
    static constexpr uint64_t header_for_f95 = 1593836033ULL;
    static constexpr uint64_t header_for_f96 = 1610613249ULL;
    static constexpr uint64_t header_for_f97 = 1627390465ULL;
    static constexpr uint64_t header_for_f98 = 1644167681ULL;
    static constexpr uint64_t header_for_f99 = 1660944897ULL;
    static constexpr uint64_t header_for_f100 = 1677722113ULL;
    static constexpr uint64_t header_for_f101 = 1694499329ULL;
    static constexpr uint64_t header_for_f102 = 1711276545ULL;
    static constexpr uint64_t header_for_f103 = 1728053761ULL;
    static constexpr uint64_t header_for_f104 = 1744830977ULL;
    static constexpr uint64_t header_for_f105 = 1761608193ULL;
    static constexpr uint64_t header_for_f106 = 1778385409ULL;
    static constexpr uint64_t header_for_f107 = 1795162625ULL;
    static constexpr uint64_t header_for_f108 = 1811939841ULL;
    static constexpr uint64_t header_for_f109 = 1828717057ULL;
    static constexpr uint64_t header_for_f110 = 1845494273ULL;
    static constexpr uint64_t header_for_f111 = 1862271489ULL;
    static constexpr uint64_t header_for_f112 = 1879048705ULL;
    static constexpr uint64_t header_for_f113 = 1895825921ULL;
    static constexpr uint64_t header_for_f114 = 1912603137ULL;
    static constexpr uint64_t header_for_f115 = 1929380353ULL;
    static constexpr uint64_t header_for_f116 = 1946157569ULL;
    static constexpr uint64_t header_for_f117 = 1962934785ULL;
    static constexpr uint64_t header_for_f118 = 1979712001ULL;
    static constexpr uint64_t header_for_f119 = 1996489217ULL;
    static constexpr uint64_t header_for_f120 = 2013266433ULL;
    static constexpr uint64_t header_for_f121 = 2030043649ULL;
    static constexpr uint64_t header_for_f122 = 2046820865ULL;
    static constexpr uint64_t header_for_f123 = 2063598081ULL;
    static constexpr uint64_t header_for_f124 = 2080375297ULL;
    static constexpr uint64_t header_for_f125 = 2097152513ULL;
    static constexpr uint64_t header_for_f126 = 2113929729ULL;
    static constexpr uint64_t header_for_f127 = 2130706945ULL;
    static constexpr uint64_t header_for_f128 = 2147484161ULL;
    static constexpr uint64_t header_for_f129 = 2164261377ULL;
    static constexpr uint64_t header_for_f130 = 2181038593ULL;
    static constexpr uint64_t header_for_f131 = 2197815809ULL;
    static constexpr uint64_t header_for_f132 = 2214593025ULL;
    static constexpr uint64_t header_for_f133 = 2231370241ULL;
    static constexpr uint64_t header_for_f134 = 2248147457ULL;
    static constexpr uint64_t header_for_f135 = 2264924673ULL;
    static constexpr uint64_t header_for_f136 = 2281701889ULL;
    static constexpr uint64_t header_for_f137 = 2298479105ULL;
    static constexpr uint64_t header_for_f138 = 2315256321ULL;
    static constexpr uint64_t header_for_f139 = 2332033537ULL;
    static constexpr uint64_t header_for_f140 = 2348810753ULL;
    static constexpr uint64_t header_for_f141 = 2365587969ULL;
    static constexpr uint64_t header_for_f142 = 2382365185ULL;
    static constexpr uint64_t header_for_f143 = 2399142401ULL;
    static constexpr uint64_t header_for_f144 = 2415919617ULL;
    static constexpr uint64_t header_for_f145 = 2432696833ULL;
    static constexpr uint64_t header_for_f146 = 2449474049ULL;
    static constexpr uint64_t header_for_f147 = 2466251265ULL;
    static constexpr uint64_t header_for_f148 = 2483028481ULL;
    static constexpr uint64_t header_for_f149 = 2499805697ULL;
    static constexpr uint64_t header_for_f150 = 2516582913ULL;
    static constexpr uint64_t header_for_f151 = 2533360129ULL;
    static constexpr uint64_t header_for_f152 = 2550137345ULL;
    static constexpr uint64_t header_for_f153 = 2566914561ULL;
    static constexpr uint64_t header_for_f154 = 2583691777ULL;
    static constexpr uint64_t header_for_f155 = 2600468993ULL;
    static constexpr uint64_t header_for_f156 = 2617246209ULL;
    static constexpr uint64_t header_for_f157 = 2634023425ULL;
    static constexpr uint64_t header_for_f158 = 2650800641ULL;
    static constexpr uint64_t header_for_f159 = 2667577857ULL;
    static constexpr uint64_t header_for_f160 = 2684355073ULL;
    static constexpr uint64_t header_for_f161 = 2701132289ULL;
    static constexpr uint64_t header_for_f162 = 2717909505ULL;
    static constexpr uint64_t header_for_f163 = 2734686721ULL;
    static constexpr uint64_t header_for_f164 = 2751463937ULL;
    static constexpr uint64_t header_for_f165 = 2768241153ULL;
    static constexpr uint64_t header_for_f166 = 2785018369ULL;
    static constexpr uint64_t header_for_f167 = 2801795585ULL;
    static constexpr uint64_t header_for_f168 = 2818572801ULL;
    static constexpr uint64_t header_for_f169 = 2835350017ULL;
    static constexpr uint64_t header_for_f170 = 2852127233ULL;
    static constexpr uint64_t header_for_f171 = 2868904449ULL;
    static constexpr uint64_t header_for_f172 = 2885681665ULL;
    static constexpr uint64_t header_for_f173 = 2902458881ULL;
    static constexpr uint64_t header_for_f174 = 2919236097ULL;
    static constexpr uint64_t header_for_f175 = 2936013313ULL;
    static constexpr uint64_t header_for_f176 = 2952790529ULL;
    static constexpr uint64_t header_for_f177 = 2969567745ULL;
    static constexpr uint64_t header_for_f178 = 2986344961ULL;
    static constexpr uint64_t header_for_f179 = 3003122177ULL;
    static constexpr uint64_t header_for_f180 = 3019899393ULL;
    static constexpr uint64_t header_for_f181 = 3036676609ULL;
    static constexpr uint64_t header_for_f182 = 3053453825ULL;
    static constexpr uint64_t header_for_f183 = 3070231041ULL;
    static constexpr uint64_t header_for_f184 = 3087008257ULL;
    static constexpr uint64_t header_for_f185 = 3103785473ULL;
    static constexpr uint64_t header_for_f186 = 3120562689ULL;
    static constexpr uint64_t header_for_f187 = 3137339905ULL;
    static constexpr uint64_t header_for_f188 = 3154117121ULL;
    static constexpr uint64_t header_for_f189 = 3170894337ULL;
    static constexpr uint64_t header_for_f190 = 3187671553ULL;
    static constexpr uint64_t header_for_f191 = 3204448769ULL;
    static constexpr uint64_t header_for_f192 = 3221225985ULL;
    static constexpr uint64_t header_for_f193 = 3238003201ULL;
    static constexpr uint64_t header_for_f194 = 3254780417ULL;
    static constexpr uint64_t header_for_f195 = 3271557633ULL;
    static constexpr uint64_t header_for_f196 = 3288334849ULL;
    static constexpr uint64_t header_for_f197 = 3305112065ULL;
    static constexpr uint64_t header_for_f198 = 3321889281ULL;
    static constexpr uint64_t header_for_f199 = 3338666497ULL;
    static constexpr uint64_t header_for_f200 = 3355443713ULL;
    static constexpr uint64_t header_for_f201 = 3372220929ULL;
    static constexpr uint64_t header_for_f202 = 3388998145ULL;
    static constexpr uint64_t header_for_f203 = 3405775361ULL;
    static constexpr uint64_t header_for_f204 = 3422552577ULL;
    static constexpr uint64_t header_for_f205 = 3439329793ULL;
    static constexpr uint64_t header_for_f206 = 3456107009ULL;
    static constexpr uint64_t header_for_f207 = 3472884225ULL;
    static constexpr uint64_t header_for_f208 = 3489661441ULL;
    static constexpr uint64_t header_for_f209 = 3506438657ULL;
    static constexpr uint64_t header_for_f210 = 3523215873ULL;
    static constexpr uint64_t header_for_f211 = 3539993089ULL;
    static constexpr uint64_t header_for_f212 = 3556770305ULL;
    static constexpr uint64_t header_for_f213 = 3573547521ULL;
    static constexpr uint64_t header_for_f214 = 3590324737ULL;
    static constexpr uint64_t header_for_f215 = 3607101953ULL;
    static constexpr uint64_t header_for_f216 = 3623879169ULL;
    static constexpr uint64_t header_for_f217 = 3640656385ULL;
    static constexpr uint64_t header_for_f218 = 3657433601ULL;
    static constexpr uint64_t header_for_f219 = 3674210817ULL;
    static constexpr uint64_t header_for_f220 = 3690988033ULL;
    static constexpr uint64_t header_for_f221 = 3707765249ULL;
    static constexpr uint64_t header_for_f222 = 3724542465ULL;
    static constexpr uint64_t header_for_f223 = 3741319681ULL;
    static constexpr uint64_t header_for_f224 = 3758096897ULL;
    static constexpr uint64_t header_for_f225 = 3774874113ULL;
    static constexpr uint64_t header_for_f226 = 3791651329ULL;
    static constexpr uint64_t header_for_f227 = 3808428545ULL;
    static constexpr uint64_t header_for_f228 = 3825205761ULL;
    static constexpr uint64_t header_for_f229 = 3841982977ULL;
    static constexpr uint64_t header_for_f230 = 3858760193ULL;
    static constexpr uint64_t header_for_f231 = 3875537409ULL;
    static constexpr uint64_t header_for_f232 = 3892314625ULL;
    static constexpr uint64_t header_for_f233 = 3909091841ULL;
    static constexpr uint64_t header_for_f234 = 3925869057ULL;
    static constexpr uint64_t header_for_f235 = 3942646273ULL;
    static constexpr uint64_t header_for_f236 = 3959423489ULL;
    static constexpr uint64_t header_for_f237 = 3976200705ULL;
    static constexpr uint64_t header_for_f238 = 3992977921ULL;
    static constexpr uint64_t header_for_f239 = 4009755137ULL;
    static constexpr uint64_t header_for_f240 = 4026532353ULL;
    static constexpr uint64_t header_for_f241 = 4043309569ULL;
    static constexpr uint64_t header_for_f242 = 4060086785ULL;
    static constexpr uint64_t header_for_f243 = 4076864001ULL;
    static constexpr uint64_t header_for_f244 = 4093641217ULL;
    static constexpr uint64_t header_for_f245 = 4110418433ULL;
    static constexpr uint64_t header_for_f246 = 4127195649ULL;
    static constexpr uint64_t header_for_f247 = 4143972865ULL;
    static constexpr uint64_t header_for_f248 = 4160750081ULL;
    static constexpr uint64_t header_for_f249 = 4177527297ULL;
    static constexpr uint64_t header_for_f250 = 4194304513ULL;
    static constexpr uint64_t header_for_f251 = 4211081729ULL;
    static constexpr uint64_t header_for_f252 = 4227858945ULL;
    static constexpr uint64_t header_for_f253 = 4244636161ULL;
    static constexpr uint64_t header_for_f254 = 4261413377ULL;
    static constexpr uint64_t header_for_f255 = 4278190593ULL;
    static constexpr uint64_t header_for_f256 = 4294967809ULL;
    static constexpr uint64_t header_for_f257 = 4311745025ULL;
    static constexpr uint64_t header_for_f258 = 4328522241ULL;
    static constexpr uint64_t header_for_f259 = 4345299457ULL;
    static constexpr uint64_t header_for_f260 = 4362076673ULL;
    static constexpr uint64_t header_for_f261 = 4378853889ULL;
    static constexpr uint64_t header_for_f262 = 4395631105ULL;
    static constexpr uint64_t header_for_f263 = 4412408321ULL;
    static constexpr uint64_t header_for_f264 = 4429185537ULL;
    static constexpr uint64_t header_for_f265 = 4445962753ULL;
    static constexpr uint64_t header_for_f266 = 4462739969ULL;
    static constexpr uint64_t header_for_f267 = 4479517185ULL;
    static constexpr uint64_t header_for_f268 = 4496294401ULL;
    static constexpr uint64_t header_for_f269 = 4513071617ULL;
    static constexpr uint64_t header_for_f270 = 4529848833ULL;
    static constexpr uint64_t header_for_f271 = 4546626049ULL;
    static constexpr uint64_t header_for_f272 = 4563403265ULL;
    static constexpr uint64_t header_for_f273 = 4580180481ULL;
    static constexpr uint64_t header_for_f274 = 4596957697ULL;
    static constexpr uint64_t header_for_f275 = 4613734913ULL;
    static constexpr uint64_t header_for_f276 = 4630512129ULL;
    static constexpr uint64_t header_for_f277 = 4647289345ULL;
    static constexpr uint64_t header_for_f278 = 4664066561ULL;
    static constexpr uint64_t header_for_f279 = 4680843777ULL;
    static constexpr uint64_t header_for_f280 = 4697620993ULL;
    static constexpr uint64_t header_for_f281 = 4714398209ULL;
    static constexpr uint64_t header_for_f282 = 4731175425ULL;
    static constexpr uint64_t header_for_f283 = 4747952641ULL;
    static constexpr uint64_t header_for_f284 = 4764729857ULL;
    static constexpr uint64_t header_for_f285 = 4781507073ULL;
    static constexpr uint64_t header_for_f286 = 4798284289ULL;
    static constexpr uint64_t header_for_f287 = 4815061505ULL;
    static constexpr uint64_t header_for_f288 = 4831838721ULL;
    static constexpr uint64_t header_for_f289 = 4848615937ULL;
    static constexpr uint64_t header_for_f290 = 4865393153ULL;
    static constexpr uint64_t header_for_f291 = 4882170369ULL;
    static constexpr uint64_t header_for_f292 = 4898947585ULL;
    static constexpr uint64_t header_for_f293 = 4915724801ULL;
    static constexpr uint64_t header_for_f294 = 4932502017ULL;
    static constexpr uint64_t header_for_f295 = 4949279233ULL;
    static constexpr uint64_t header_for_f296 = 4966056449ULL;
    static constexpr uint64_t header_for_f297 = 4982833665ULL;
    static constexpr uint64_t header_for_f298 = 4999610881ULL;
    static constexpr uint64_t header_for_f299 = 5016388097ULL;
    static constexpr uint64_t header_for_f300 = 5033165313ULL;
    static constexpr uint64_t header_for_f301 = 5049942529ULL;
    static constexpr uint64_t header_for_f302 = 5066719745ULL;
    static constexpr uint64_t header_for_f303 = 5083496961ULL;
    static constexpr uint64_t header_for_f304 = 5100274177ULL;
    static constexpr uint64_t header_for_f305 = 5117051393ULL;
    static constexpr uint64_t header_for_f306 = 5133828609ULL;
    static constexpr uint64_t header_for_f307 = 5150605825ULL;
    static constexpr uint64_t header_for_f308 = 5167383041ULL;
    static constexpr uint64_t header_for_f309 = 5184160257ULL;
    static constexpr uint64_t header_for_f310 = 5200937473ULL;
    static constexpr uint64_t header_for_f311 = 5217714689ULL;
    static constexpr uint64_t header_for_f312 = 5234491905ULL;
    static constexpr uint64_t header_for_f313 = 5251269121ULL;
    static constexpr uint64_t header_for_f314 = 5268046337ULL;
    static constexpr uint64_t header_for_f315 = 5284823553ULL;
    static constexpr uint64_t header_for_f316 = 5301600769ULL;
    static constexpr uint64_t header_for_f317 = 5318377985ULL;
    static constexpr uint64_t header_for_f318 = 5335155201ULL;
    static constexpr uint64_t header_for_f319 = 5351932417ULL;
    static constexpr uint64_t header_for_f320 = 5368709633ULL;
    static constexpr uint64_t header_for_f321 = 5385486849ULL;
    static constexpr uint64_t header_for_f322 = 5402264065ULL;
    static constexpr uint64_t header_for_f323 = 5419041281ULL;
    static constexpr uint64_t header_for_f324 = 5435818497ULL;
    static constexpr uint64_t header_for_f325 = 5452595713ULL;
    static constexpr uint64_t header_for_f326 = 5469372929ULL;
    static constexpr uint64_t header_for_f327 = 5486150145ULL;
    static constexpr uint64_t header_for_f328 = 5502927361ULL;
    static constexpr uint64_t header_for_f329 = 5519704577ULL;
    static constexpr uint64_t header_for_f330 = 5536481793ULL;
    static constexpr uint64_t header_for_f331 = 5553259009ULL;
    static constexpr uint64_t header_for_f332 = 5570036225ULL;
    static constexpr uint64_t header_for_f333 = 5586813441ULL;
    static constexpr uint64_t header_for_f334 = 5603590657ULL;
    static constexpr uint64_t header_for_f335 = 5620367873ULL;
    static constexpr uint64_t header_for_f336 = 5637145089ULL;
    static constexpr uint64_t header_for_f337 = 5653922305ULL;
    static constexpr uint64_t header_for_f338 = 5670699521ULL;
    static constexpr uint64_t header_for_f339 = 5687476737ULL;
    static constexpr uint64_t header_for_f340 = 5704253953ULL;
    static constexpr uint64_t header_for_f341 = 5721031169ULL;
    static constexpr uint64_t header_for_f342 = 5737808385ULL;
    static constexpr uint64_t header_for_f343 = 5754585601ULL;
    static constexpr uint64_t header_for_f344 = 5771362817ULL;
    static constexpr uint64_t header_for_f345 = 5788140033ULL;
    static constexpr uint64_t header_for_f346 = 5804917249ULL;
    static constexpr uint64_t header_for_f347 = 5821694465ULL;
    static constexpr uint64_t header_for_f348 = 5838471681ULL;
    static constexpr uint64_t header_for_f349 = 5855248897ULL;
    static constexpr uint64_t header_for_f350 = 5872026113ULL;
    static constexpr uint64_t header_for_f351 = 5888803329ULL;
    static constexpr uint64_t header_for_f352 = 5905580545ULL;
    static constexpr uint64_t header_for_f353 = 5922357761ULL;
    static constexpr uint64_t header_for_f354 = 5939134977ULL;
    static constexpr uint64_t header_for_f355 = 5955912193ULL;
    static constexpr uint64_t header_for_f356 = 5972689409ULL;
    static constexpr uint64_t header_for_f357 = 5989466625ULL;
    static constexpr uint64_t header_for_f358 = 6006243841ULL;
    static constexpr uint64_t header_for_f359 = 6023021057ULL;
    static constexpr uint64_t header_for_f360 = 6039798273ULL;
    static constexpr uint64_t header_for_f361 = 6056575489ULL;
    static constexpr uint64_t header_for_f362 = 6073352705ULL;
    static constexpr uint64_t header_for_f363 = 6090129921ULL;
    static constexpr uint64_t header_for_f364 = 6106907137ULL;
    static constexpr uint64_t header_for_f365 = 6123684353ULL;
    static constexpr uint64_t header_for_f366 = 6140461569ULL;
    static constexpr uint64_t header_for_f367 = 6157238785ULL;
    static constexpr uint64_t header_for_f368 = 6174016001ULL;
    static constexpr uint64_t header_for_f369 = 6190793217ULL;
    static constexpr uint64_t header_for_f370 = 6207570433ULL;
    static constexpr uint64_t header_for_f371 = 6224347649ULL;
    static constexpr uint64_t header_for_f372 = 6241124865ULL;
    static constexpr uint64_t header_for_f373 = 6257902081ULL;
    static constexpr uint64_t header_for_f374 = 6274679297ULL;
    static constexpr uint64_t header_for_f375 = 6291456513ULL;
    static constexpr uint64_t header_for_f376 = 6308233729ULL;
    static constexpr uint64_t header_for_f377 = 6325010945ULL;
    static constexpr uint64_t header_for_f378 = 6341788161ULL;
    static constexpr uint64_t header_for_f379 = 6358565377ULL;
    static constexpr uint64_t header_for_f380 = 6375342593ULL;
    static constexpr uint64_t header_for_f381 = 6392119809ULL;
    static constexpr uint64_t header_for_f382 = 6408897025ULL;
    static constexpr uint64_t header_for_f383 = 6425674241ULL;
    static constexpr uint64_t header_for_f384 = 6442451457ULL;
    static constexpr uint64_t header_for_f385 = 6459228673ULL;
    static constexpr uint64_t header_for_f386 = 6476005889ULL;
    static constexpr uint64_t header_for_f387 = 6492783105ULL;
    static constexpr uint64_t header_for_f388 = 6509560321ULL;
    static constexpr uint64_t header_for_f389 = 6526337537ULL;
    static constexpr uint64_t header_for_f390 = 6543114753ULL;
    static constexpr uint64_t header_for_f391 = 6559891969ULL;
    static constexpr uint64_t header_for_f392 = 6576669185ULL;
    static constexpr uint64_t header_for_f393 = 6593446401ULL;
    static constexpr uint64_t header_for_f394 = 6610223617ULL;
    static constexpr uint64_t header_for_f395 = 6627000833ULL;
    static constexpr uint64_t header_for_f396 = 6643778049ULL;
    static constexpr uint64_t header_for_f397 = 6660555265ULL;
    static constexpr uint64_t header_for_f398 = 6677332481ULL;
    static constexpr uint64_t header_for_f399 = 6694109697ULL;
    static constexpr uint64_t header_for_f400 = 6710886913ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f1, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f2(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f2, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f3(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f3, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f4(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f4, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f5(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f5, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f6(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f6, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f7(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f7, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f8(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f8, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f9(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f9, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f10(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f10, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f11(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f11, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f12(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f12, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f13(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f13, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f14(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f14, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f15(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f15, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f16(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f16, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f17(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f17, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f18(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f18, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f19(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f19, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f20(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f20, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f21(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f21, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f22(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f22, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f23(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f23, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f24(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f24, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f25(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f25, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f26(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f26, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f27(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f27, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f28(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f28, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f29(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f29, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f30(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f30, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f31(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f31, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f32(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f32, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f33(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f33, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f34(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f34, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f35(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f35, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f36(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f36, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f37(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f37, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f38(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f38, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f39(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f39, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f40(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f40, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f41(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f41, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f42(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f42, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f43(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f43, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f44(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f44, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f45(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f45, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f46(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f46, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f47(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f47, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f48(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f48, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f49(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f49, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f50(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f50, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f51(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f51, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f52(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f52, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f53(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f53, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f54(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f54, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f55(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f55, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f56(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f56, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f57(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f57, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f58(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f58, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f59(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f59, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f60(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f60, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f61(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f61, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f62(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f62, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f63(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f63, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f64(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f64, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f65(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f65, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f66(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f66, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f67(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f67, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f68(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f68, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f69(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f69, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f70(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f70, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f71(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f71, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f72(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f72, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f73(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f73, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f74(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f74, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f75(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f75, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f76(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f76, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f77(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f77, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f78(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f78, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f79(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f79, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f80(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f80, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f81(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f81, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f82(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f82, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f83(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f83, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f84(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f84, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f85(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f85, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f86(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f86, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f87(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f87, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f88(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f88, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f89(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f89, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f90(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f90, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f91(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f91, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f92(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f92, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f93(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f93, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f94(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f94, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f95(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f95, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f96(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f96, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f97(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f97, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f98(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f98, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f99(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f99, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f100(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f100, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f101(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f101, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f102(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f102, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f103(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f103, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f104(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f104, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f105(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f105, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f106(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f106, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f107(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f107, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f108(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f108, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f109(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f109, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f110(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f110, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f111(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f111, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f112(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f112, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f113(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f113, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f114(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f114, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f115(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f115, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f116(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f116, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f117(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f117, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f118(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f118, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f119(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f119, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f120(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f120, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f121(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f121, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f122(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f122, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f123(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f123, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f124(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f124, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f125(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f125, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f126(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f126, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f127(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f127, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f128(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f128, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f129(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f129, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f130(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f130, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f131(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f131, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f132(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f132, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f133(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f133, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f134(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f134, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f135(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f135, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f136(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f136, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f137(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f137, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f138(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f138, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f139(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f139, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f140(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f140, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f141(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f141, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f142(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f142, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f143(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f143, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f144(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f144, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f145(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f145, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f146(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f146, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f147(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f147, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f148(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f148, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f149(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f149, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f150(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f150, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f151(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f151, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f152(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f152, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f153(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f153, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f154(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f154, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f155(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f155, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f156(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f156, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f157(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f157, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f158(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f158, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f159(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f159, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f160(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f160, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f161(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f161, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f162(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f162, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f163(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f163, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f164(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f164, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f165(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f165, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f166(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f166, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f167(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f167, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f168(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f168, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f169(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f169, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f170(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f170, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f171(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f171, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f172(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f172, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f173(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f173, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f174(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f174, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f175(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f175, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f176(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f176, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f177(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f177, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f178(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f178, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f179(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f179, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f180(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f180, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f181(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f181, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f182(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f182, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f183(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f183, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f184(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f184, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f185(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f185, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f186(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f186, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f187(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f187, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f188(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f188, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f189(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f189, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f190(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f190, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f191(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f191, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f192(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f192, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f193(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f193, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f194(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f194, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f195(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f195, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f196(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f196, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f197(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f197, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f198(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f198, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f199(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f199, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f200(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f200, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f201(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f201, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f202(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f202, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f203(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f203, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f204(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f204, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f205(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f205, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f206(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f206, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f207(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f207, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f208(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f208, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f209(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f209, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f210(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f210, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f211(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f211, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f212(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f212, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f213(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f213, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f214(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f214, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f215(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f215, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f216(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f216, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f217(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f217, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f218(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f218, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f219(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f219, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f220(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f220, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f221(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f221, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f222(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f222, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f223(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f223, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f224(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f224, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f225(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f225, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f226(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f226, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f227(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f227, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f228(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f228, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f229(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f229, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f230(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f230, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f231(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f231, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f232(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f232, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f233(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f233, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f234(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f234, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f235(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f235, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f236(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f236, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f237(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f237, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f238(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f238, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f239(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f239, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f240(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f240, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f241(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f241, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f242(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f242, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f243(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f243, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f244(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f244, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f245(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f245, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f246(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f246, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f247(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f247, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f248(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f248, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f249(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f249, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f250(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f250, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f251(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f251, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f252(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f252, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f253(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f253, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f254(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f254, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f255(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f255, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f256(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f256, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f257(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f257, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f258(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f258, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f259(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f259, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f260(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f260, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f261(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f261, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f262(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f262, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f263(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f263, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f264(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f264, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f265(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f265, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f266(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f266, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f267(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f267, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f268(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f268, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f269(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f269, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f270(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f270, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f271(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f271, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f272(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f272, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f273(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f273, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f274(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f274, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f275(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f275, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f276(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f276, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f277(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f277, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f278(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f278, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f279(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f279, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f280(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f280, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f281(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f281, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f282(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f282, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f283(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f283, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f284(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f284, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f285(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f285, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f286(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f286, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f287(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f287, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f288(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f288, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f289(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f289, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f290(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f290, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f291(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f291, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f292(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f292, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f293(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f293, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f294(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f294, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f295(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f295, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f296(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f296, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f297(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f297, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f298(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f298, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f299(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f299, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f300(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f300, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f301(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f301, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f302(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f302, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f303(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f303, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f304(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f304, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f305(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f305, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f306(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f306, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f307(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f307, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f308(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f308, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f309(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f309, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f310(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f310, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f311(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f311, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f312(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f312, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f313(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f313, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f314(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f314, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f315(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f315, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f316(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f316, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f317(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f317, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f318(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f318, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f319(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f319, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f320(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f320, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f321(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f321, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f322(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f322, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f323(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f323, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f324(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f324, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f325(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f325, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f326(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f326, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f327(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f327, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f328(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f328, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f329(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f329, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f330(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f330, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f331(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f331, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f332(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f332, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f333(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f333, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f334(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f334, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f335(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f335, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f336(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f336, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f337(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f337, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f338(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f338, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f339(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f339, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f340(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f340, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f341(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f341, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f342(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f342, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f343(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f343, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f344(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f344, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f345(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f345, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f346(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f346, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f347(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f347, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f348(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f348, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f349(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f349, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f350(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f350, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f351(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f351, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f352(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f352, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f353(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f353, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f354(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f354, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f355(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f355, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f356(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f356, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f357(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f357, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f358(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f358, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f359(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f359, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f360(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f360, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f361(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f361, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f362(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f362, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f363(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f363, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f364(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f364, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f365(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f365, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f366(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f366, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f367(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f367, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f368(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f368, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f369(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f369, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f370(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f370, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f371(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f371, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f372(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f372, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f373(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f373, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f374(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f374, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f375(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f375, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f376(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f376, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f377(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f377, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f378(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f378, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f379(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f379, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f380(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f380, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f381(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f381, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f382(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f382, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f383(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f383, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f384(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f384, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f385(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f385, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f386(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f386, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f387(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f387, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f388(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f388, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f389(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f389, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f390(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f390, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f391(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f391, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f392(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f392, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f393(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f393, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f394(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f394, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f395(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f395, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f396(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f396, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f397(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f397, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f398(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f398, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f399(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f399, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f400(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f400, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
