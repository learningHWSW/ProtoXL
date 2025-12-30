#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

struct RawData_Product {
    std::vector<std::string> f1;
};

inline RawData_Product prepare_benchmark_data() {
    RawData_Product data;

    // Repeated f1 (2 items)
    data.f1.push_back("Elp6v13WDyvPSr1VBR4EbHjd3wQNvND5FkASyfTIY2zgQsmiQz08O5aiTjBQADW63OmRPVBYuAOT0fWHLHyUth9jyyBw88V1JvrRwKkGIBrokATYiPTy0jwOthcXDtgOGRMu8wRJVfG75JAxalLz3pt6e3YrUDmbmqOAGNIvgtekGnrCZxSztp8vmvgIBhG");
    data.f1.push_back("s7dQ9aHB1pZx3ebVyFE11FOigK4ic1tXFDkP0G6LzriDSjrIn7o");


    return data;
}