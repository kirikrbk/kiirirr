#pragma once
#include "../memory/reader.hpp"
struct StandsConfig {
    std::vector<int> static_distances;
    float static_respawn_s;
    float dynamic_speed_min, dynamic_speed_max, dynamic_respawn_s;
    int frag_limit, time_limit_min;
};
class Stands {
public:
    void apply(Reader& r, const StandsConfig& cfg, bool static_on, bool dynamic_on);
    void reset();
private:
    bool static_on_ = false, dynamic_on_ = false;
};
