
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

class FPGA_Friendly_Product {
public:
    static constexpr size_t BLOCK_SIZE      = 32;
    static constexpr size_t HEADER_OFFSET   = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 40001024;
    static constexpr size_t DEFAULT_GF      = 10;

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

    struct DynBuf {
        uint8_t* data = nullptr;
        size_t size = 0;
        size_t capacity = 0;
        size_t growth_factor = DEFAULT_GF;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {
            data = new uint8_t[capacity];
        }
        ~DynBuf() { delete[] data; }
        void reserve(size_t n) {
            if (n <= capacity) return;
            size_t new_cap = capacity;
            if (new_cap == 0) new_cap = 1024;
            while (new_cap < n) {
                size_t next_cap = new_cap * growth_factor;
                if (next_cap < new_cap) { new_cap = n; break; }
                new_cap = next_cap;
            }
            uint8_t* newbuf = new uint8_t[new_cap];
            if (size > 0) {
                memcpy(newbuf, data, size);
            }
            delete[] data;
            data = newbuf;
            capacity = new_cap;
        }
    };

    DynBuf flat_buf;
    size_t tmp_off = BLOCK_SIZE;
    uint8_t* cursor = nullptr;

    explicit FPGA_Friendly_Product(size_t gf = DEFAULT_GF) 
        : flat_buf(gf, INITIAL_ALLOC_SIZE) {
        cursor = flat_buf.data + tmp_off;
    }

    // [String] Field: f1
    void set_f1(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f1, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f2
    void set_f2(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f2, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f3
    void set_f3(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f3, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f4
    void set_f4(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f4, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f5
    void set_f5(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f5, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f6
    void set_f6(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f6, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f7
    void set_f7(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f7, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f8
    void set_f8(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f8, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f9
    void set_f9(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f9, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f10
    void set_f10(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f10, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f11
    void set_f11(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f11, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f12
    void set_f12(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f12, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f13
    void set_f13(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f13, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f14
    void set_f14(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f14, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f15
    void set_f15(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f15, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f16
    void set_f16(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f16, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f17
    void set_f17(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f17, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f18
    void set_f18(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f18, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f19
    void set_f19(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f19, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f20
    void set_f20(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f20, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f21
    void set_f21(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f21, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f22
    void set_f22(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f22, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f23
    void set_f23(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f23, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f24
    void set_f24(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f24, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f25
    void set_f25(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f25, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f26
    void set_f26(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f26, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f27
    void set_f27(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f27, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f28
    void set_f28(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f28, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f29
    void set_f29(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f29, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f30
    void set_f30(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f30, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f31
    void set_f31(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f31, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f32
    void set_f32(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f32, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f33
    void set_f33(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f33, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f34
    void set_f34(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f34, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f35
    void set_f35(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f35, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f36
    void set_f36(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f36, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f37
    void set_f37(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f37, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f38
    void set_f38(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f38, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f39
    void set_f39(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f39, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f40
    void set_f40(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f40, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f41
    void set_f41(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f41, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f42
    void set_f42(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f42, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f43
    void set_f43(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f43, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f44
    void set_f44(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f44, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f45
    void set_f45(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f45, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f46
    void set_f46(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f46, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f47
    void set_f47(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f47, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f48
    void set_f48(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f48, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f49
    void set_f49(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f49, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f50
    void set_f50(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f50, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f51
    void set_f51(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f51, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f52
    void set_f52(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f52, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f53
    void set_f53(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f53, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f54
    void set_f54(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f54, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f55
    void set_f55(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f55, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f56
    void set_f56(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f56, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f57
    void set_f57(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f57, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f58
    void set_f58(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f58, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f59
    void set_f59(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f59, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f60
    void set_f60(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f60, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f61
    void set_f61(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f61, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f62
    void set_f62(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f62, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f63
    void set_f63(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f63, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f64
    void set_f64(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f64, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f65
    void set_f65(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f65, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f66
    void set_f66(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f66, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f67
    void set_f67(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f67, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f68
    void set_f68(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f68, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f69
    void set_f69(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f69, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f70
    void set_f70(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f70, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f71
    void set_f71(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f71, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f72
    void set_f72(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f72, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f73
    void set_f73(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f73, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f74
    void set_f74(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f74, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f75
    void set_f75(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f75, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f76
    void set_f76(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f76, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f77
    void set_f77(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f77, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f78
    void set_f78(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f78, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f79
    void set_f79(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f79, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f80
    void set_f80(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f80, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f81
    void set_f81(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f81, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f82
    void set_f82(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f82, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f83
    void set_f83(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f83, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f84
    void set_f84(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f84, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f85
    void set_f85(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f85, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f86
    void set_f86(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f86, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f87
    void set_f87(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f87, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f88
    void set_f88(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f88, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f89
    void set_f89(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f89, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f90
    void set_f90(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f90, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f91
    void set_f91(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f91, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f92
    void set_f92(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f92, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f93
    void set_f93(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f93, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f94
    void set_f94(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f94, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f95
    void set_f95(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f95, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f96
    void set_f96(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f96, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f97
    void set_f97(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f97, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f98
    void set_f98(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f98, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f99
    void set_f99(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f99, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f100
    void set_f100(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f100, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f101
    void set_f101(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f101, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f102
    void set_f102(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f102, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f103
    void set_f103(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f103, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f104
    void set_f104(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f104, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f105
    void set_f105(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f105, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f106
    void set_f106(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f106, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f107
    void set_f107(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f107, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f108
    void set_f108(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f108, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f109
    void set_f109(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f109, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f110
    void set_f110(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f110, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f111
    void set_f111(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f111, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f112
    void set_f112(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f112, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f113
    void set_f113(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f113, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f114
    void set_f114(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f114, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f115
    void set_f115(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f115, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f116
    void set_f116(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f116, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f117
    void set_f117(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f117, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f118
    void set_f118(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f118, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f119
    void set_f119(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f119, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f120
    void set_f120(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f120, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f121
    void set_f121(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f121, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f122
    void set_f122(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f122, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f123
    void set_f123(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f123, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f124
    void set_f124(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f124, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f125
    void set_f125(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f125, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f126
    void set_f126(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f126, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f127
    void set_f127(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f127, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f128
    void set_f128(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f128, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f129
    void set_f129(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f129, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f130
    void set_f130(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f130, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f131
    void set_f131(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f131, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f132
    void set_f132(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f132, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f133
    void set_f133(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f133, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f134
    void set_f134(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f134, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f135
    void set_f135(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f135, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f136
    void set_f136(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f136, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f137
    void set_f137(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f137, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f138
    void set_f138(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f138, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f139
    void set_f139(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f139, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f140
    void set_f140(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f140, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f141
    void set_f141(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f141, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f142
    void set_f142(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f142, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f143
    void set_f143(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f143, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f144
    void set_f144(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f144, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f145
    void set_f145(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f145, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f146
    void set_f146(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f146, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f147
    void set_f147(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f147, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f148
    void set_f148(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f148, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f149
    void set_f149(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f149, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f150
    void set_f150(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f150, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f151
    void set_f151(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f151, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f152
    void set_f152(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f152, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f153
    void set_f153(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f153, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f154
    void set_f154(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f154, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f155
    void set_f155(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f155, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f156
    void set_f156(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f156, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f157
    void set_f157(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f157, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f158
    void set_f158(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f158, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f159
    void set_f159(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f159, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f160
    void set_f160(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f160, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f161
    void set_f161(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f161, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f162
    void set_f162(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f162, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f163
    void set_f163(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f163, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f164
    void set_f164(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f164, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f165
    void set_f165(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f165, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f166
    void set_f166(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f166, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f167
    void set_f167(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f167, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f168
    void set_f168(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f168, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f169
    void set_f169(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f169, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f170
    void set_f170(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f170, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f171
    void set_f171(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f171, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f172
    void set_f172(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f172, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f173
    void set_f173(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f173, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f174
    void set_f174(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f174, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f175
    void set_f175(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f175, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f176
    void set_f176(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f176, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f177
    void set_f177(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f177, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f178
    void set_f178(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f178, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f179
    void set_f179(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f179, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f180
    void set_f180(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f180, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f181
    void set_f181(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f181, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f182
    void set_f182(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f182, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f183
    void set_f183(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f183, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f184
    void set_f184(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f184, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f185
    void set_f185(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f185, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f186
    void set_f186(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f186, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f187
    void set_f187(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f187, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f188
    void set_f188(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f188, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f189
    void set_f189(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f189, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f190
    void set_f190(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f190, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f191
    void set_f191(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f191, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f192
    void set_f192(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f192, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f193
    void set_f193(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f193, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f194
    void set_f194(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f194, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f195
    void set_f195(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f195, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f196
    void set_f196(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f196, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f197
    void set_f197(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f197, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f198
    void set_f198(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f198, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f199
    void set_f199(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f199, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f200
    void set_f200(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f200, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f201
    void set_f201(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f201, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f202
    void set_f202(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f202, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f203
    void set_f203(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f203, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f204
    void set_f204(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f204, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f205
    void set_f205(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f205, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f206
    void set_f206(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f206, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f207
    void set_f207(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f207, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f208
    void set_f208(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f208, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f209
    void set_f209(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f209, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f210
    void set_f210(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f210, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f211
    void set_f211(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f211, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f212
    void set_f212(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f212, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f213
    void set_f213(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f213, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f214
    void set_f214(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f214, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f215
    void set_f215(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f215, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f216
    void set_f216(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f216, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f217
    void set_f217(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f217, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f218
    void set_f218(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f218, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f219
    void set_f219(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f219, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f220
    void set_f220(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f220, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f221
    void set_f221(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f221, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f222
    void set_f222(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f222, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f223
    void set_f223(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f223, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f224
    void set_f224(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f224, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f225
    void set_f225(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f225, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f226
    void set_f226(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f226, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f227
    void set_f227(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f227, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f228
    void set_f228(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f228, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f229
    void set_f229(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f229, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f230
    void set_f230(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f230, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f231
    void set_f231(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f231, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f232
    void set_f232(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f232, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f233
    void set_f233(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f233, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f234
    void set_f234(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f234, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f235
    void set_f235(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f235, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f236
    void set_f236(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f236, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f237
    void set_f237(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f237, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f238
    void set_f238(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f238, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f239
    void set_f239(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f239, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f240
    void set_f240(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f240, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f241
    void set_f241(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f241, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f242
    void set_f242(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f242, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f243
    void set_f243(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f243, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f244
    void set_f244(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f244, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f245
    void set_f245(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f245, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f246
    void set_f246(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f246, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f247
    void set_f247(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f247, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f248
    void set_f248(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f248, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f249
    void set_f249(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f249, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f250
    void set_f250(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f250, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f251
    void set_f251(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f251, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f252
    void set_f252(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f252, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f253
    void set_f253(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f253, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f254
    void set_f254(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f254, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f255
    void set_f255(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f255, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f256
    void set_f256(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f256, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f257
    void set_f257(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f257, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f258
    void set_f258(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f258, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f259
    void set_f259(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f259, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f260
    void set_f260(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f260, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f261
    void set_f261(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f261, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f262
    void set_f262(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f262, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f263
    void set_f263(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f263, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f264
    void set_f264(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f264, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f265
    void set_f265(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f265, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f266
    void set_f266(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f266, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f267
    void set_f267(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f267, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f268
    void set_f268(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f268, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f269
    void set_f269(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f269, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f270
    void set_f270(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f270, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f271
    void set_f271(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f271, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f272
    void set_f272(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f272, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f273
    void set_f273(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f273, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f274
    void set_f274(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f274, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f275
    void set_f275(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f275, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f276
    void set_f276(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f276, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f277
    void set_f277(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f277, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f278
    void set_f278(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f278, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f279
    void set_f279(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f279, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f280
    void set_f280(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f280, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f281
    void set_f281(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f281, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f282
    void set_f282(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f282, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f283
    void set_f283(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f283, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f284
    void set_f284(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f284, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f285
    void set_f285(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f285, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f286
    void set_f286(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f286, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f287
    void set_f287(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f287, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f288
    void set_f288(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f288, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f289
    void set_f289(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f289, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f290
    void set_f290(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f290, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f291
    void set_f291(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f291, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f292
    void set_f292(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f292, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f293
    void set_f293(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f293, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f294
    void set_f294(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f294, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f295
    void set_f295(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f295, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f296
    void set_f296(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f296, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f297
    void set_f297(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f297, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f298
    void set_f298(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f298, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f299
    void set_f299(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f299, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f300
    void set_f300(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f300, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f301
    void set_f301(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f301, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f302
    void set_f302(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f302, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f303
    void set_f303(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f303, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f304
    void set_f304(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f304, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f305
    void set_f305(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f305, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f306
    void set_f306(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f306, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f307
    void set_f307(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f307, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f308
    void set_f308(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f308, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f309
    void set_f309(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f309, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f310
    void set_f310(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f310, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f311
    void set_f311(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f311, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f312
    void set_f312(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f312, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f313
    void set_f313(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f313, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f314
    void set_f314(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f314, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f315
    void set_f315(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f315, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f316
    void set_f316(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f316, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f317
    void set_f317(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f317, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f318
    void set_f318(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f318, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f319
    void set_f319(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f319, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f320
    void set_f320(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f320, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f321
    void set_f321(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f321, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f322
    void set_f322(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f322, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f323
    void set_f323(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f323, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f324
    void set_f324(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f324, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f325
    void set_f325(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f325, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f326
    void set_f326(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f326, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f327
    void set_f327(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f327, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f328
    void set_f328(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f328, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f329
    void set_f329(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f329, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f330
    void set_f330(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f330, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f331
    void set_f331(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f331, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f332
    void set_f332(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f332, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f333
    void set_f333(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f333, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f334
    void set_f334(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f334, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f335
    void set_f335(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f335, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f336
    void set_f336(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f336, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f337
    void set_f337(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f337, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f338
    void set_f338(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f338, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f339
    void set_f339(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f339, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f340
    void set_f340(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f340, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f341
    void set_f341(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f341, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f342
    void set_f342(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f342, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f343
    void set_f343(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f343, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f344
    void set_f344(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f344, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f345
    void set_f345(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f345, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f346
    void set_f346(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f346, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f347
    void set_f347(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f347, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f348
    void set_f348(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f348, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f349
    void set_f349(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f349, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f350
    void set_f350(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f350, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f351
    void set_f351(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f351, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f352
    void set_f352(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f352, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f353
    void set_f353(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f353, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f354
    void set_f354(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f354, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f355
    void set_f355(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f355, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f356
    void set_f356(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f356, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f357
    void set_f357(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f357, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f358
    void set_f358(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f358, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f359
    void set_f359(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f359, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f360
    void set_f360(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f360, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f361
    void set_f361(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f361, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f362
    void set_f362(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f362, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f363
    void set_f363(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f363, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f364
    void set_f364(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f364, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f365
    void set_f365(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f365, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f366
    void set_f366(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f366, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f367
    void set_f367(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f367, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f368
    void set_f368(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f368, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f369
    void set_f369(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f369, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f370
    void set_f370(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f370, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f371
    void set_f371(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f371, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f372
    void set_f372(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f372, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f373
    void set_f373(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f373, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f374
    void set_f374(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f374, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f375
    void set_f375(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f375, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f376
    void set_f376(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f376, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f377
    void set_f377(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f377, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f378
    void set_f378(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f378, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f379
    void set_f379(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f379, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f380
    void set_f380(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f380, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f381
    void set_f381(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f381, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f382
    void set_f382(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f382, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f383
    void set_f383(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f383, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f384
    void set_f384(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f384, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f385
    void set_f385(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f385, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f386
    void set_f386(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f386, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f387
    void set_f387(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f387, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f388
    void set_f388(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f388, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f389
    void set_f389(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f389, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f390
    void set_f390(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f390, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f391
    void set_f391(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f391, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f392
    void set_f392(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f392, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f393
    void set_f393(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f393, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f394
    void set_f394(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f394, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f395
    void set_f395(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f395, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f396
    void set_f396(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f396, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f397
    void set_f397(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f397, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f398
    void set_f398(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f398, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f399
    void set_f399(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f399, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    // [String] Field: f400
    void set_f400(const char* s_ptr, size_t s_len) {
        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        memcpy(&flat_buf.data[ro], &header_for_f400, 5);
         uint16_t store_len = s_len;
         memcpy(&flat_buf.data[ro + 5], &store_len, 2);
         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);

        cursor += aligned_size;
    }

    void print_stats() const {
        printf("=== Stats for Product ===\n");
        printf("    [Memory] Capacity      : %zu bytes\n", flat_buf.capacity);
        printf("    [Memory] Used Size     : %zu bytes\n", (size_t)(cursor - flat_buf.data));
        printf("========================================\n");
    }

    const uint8_t* data() const { return flat_buf.data; }
    size_t size() const { return cursor - flat_buf.data; }
    size_t total_blocks() const {
        return ((cursor - flat_buf.data) / BLOCK_SIZE);
    }
};