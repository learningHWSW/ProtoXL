#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

struct RawData_Product {
    std::vector<int64_t> f1;
    std::vector<int64_t> f2;
    std::vector<int64_t> f3;
    std::vector<int64_t> f4;
    std::vector<int64_t> f5;
    std::vector<int64_t> f6;
    std::vector<int64_t> f7;
    std::vector<int64_t> f8;
    std::vector<int64_t> f9;
    std::vector<int64_t> f10;
};

inline RawData_Product prepare_benchmark_data() {
    RawData_Product data;

    // Repeated f1 (6 items)
    data.f1.push_back(1537335905);
    data.f1.push_back(740048551);
    data.f1.push_back(356947324);
    data.f1.push_back(1442292589);
    data.f1.push_back(-1501211085);
    data.f1.push_back(1057043366);

    // Repeated f2 (5 items)
    data.f2.push_back(-264417074);
    data.f2.push_back(-1808836817);
    data.f2.push_back(267865270);
    data.f2.push_back(46092674);
    data.f2.push_back(-355835459);

    // Repeated f3 (9 items)
    data.f3.push_back(56804249);
    data.f3.push_back(-1699016723);
    data.f3.push_back(-1086395987);
    data.f3.push_back(-144895233);
    data.f3.push_back(645974928);
    data.f3.push_back(576120841);
    data.f3.push_back(-479611589);
    data.f3.push_back(1105335114);
    data.f3.push_back(-1344259730);

    // Repeated f4 (9 items)
    data.f4.push_back(-915224211);
    data.f4.push_back(1542059031);
    data.f4.push_back(-528815800);
    data.f4.push_back(-1791675286);
    data.f4.push_back(241735002);
    data.f4.push_back(-679067462);
    data.f4.push_back(-220029416);
    data.f4.push_back(-21692048);
    data.f4.push_back(-1397682554);

    // Repeated f5 (5 items)
    data.f5.push_back(-1831463317);
    data.f5.push_back(977348388);
    data.f5.push_back(-768048645);
    data.f5.push_back(1262368726);
    data.f5.push_back(-1631884733);

    // Repeated f6 (10 items)
    data.f6.push_back(1512659327);
    data.f6.push_back(-1837323454);
    data.f6.push_back(-380861831);
    data.f6.push_back(-307219076);
    data.f6.push_back(1789142378);
    data.f6.push_back(-374168331);
    data.f6.push_back(1243370392);
    data.f6.push_back(1504038167);
    data.f6.push_back(1015113089);
    data.f6.push_back(1930925881);

    // Repeated f7 (9 items)
    data.f7.push_back(-2702172);
    data.f7.push_back(-538249913);
    data.f7.push_back(-2108782725);
    data.f7.push_back(794937851);
    data.f7.push_back(1134453320);
    data.f7.push_back(1557027269);
    data.f7.push_back(930029520);
    data.f7.push_back(-743003298);
    data.f7.push_back(362902568);

    // Repeated f8 (8 items)
    data.f8.push_back(590529711);
    data.f8.push_back(-654679648);
    data.f8.push_back(39222730);
    data.f8.push_back(-1594844541);
    data.f8.push_back(-778551144);
    data.f8.push_back(-1244812708);
    data.f8.push_back(-1508735956);
    data.f8.push_back(-164944943);

    // Repeated f9 (9 items)
    data.f9.push_back(354422556);
    data.f9.push_back(1783031605);
    data.f9.push_back(-647187484);
    data.f9.push_back(-2034662965);
    data.f9.push_back(-1547282922);
    data.f9.push_back(-1982280290);
    data.f9.push_back(591590495);
    data.f9.push_back(1597379763);
    data.f9.push_back(-1089851788);

    // Repeated f10 (10 items)
    data.f10.push_back(-762735513);
    data.f10.push_back(1587105024);
    data.f10.push_back(1914542096);
    data.f10.push_back(989822505);
    data.f10.push_back(2113748456);
    data.f10.push_back(-1635914436);
    data.f10.push_back(-230199599);
    data.f10.push_back(-725041842);
    data.f10.push_back(1828431103);
    data.f10.push_back(446018248);


    return data;
}